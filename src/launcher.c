#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *label;
    const char *description;
    const char *binary;
    const char *arg;
    const char *gtk_csd_env;
} TestOption;

typedef struct {
    const TestOption *option;
    GtkLabel *status_label;
} ButtonContext;

static const TestOption TEST_OPTIONS[] = {
    {
        .label = "GTK3 SSD",
        .description = "GTK3 — Server-Side Decorations (Pencere Yöneticisi Başlık Çubuğu)",
        .binary = "libexec/gtk-tester-gtk3",
        .arg = "--ssd",
        .gtk_csd_env = "0",
    },
    {
        .label = "GTK3 CSD",
        .description = "GTK3 — Client-Side Decorations (GtkHeaderBar)",
        .binary = "libexec/gtk-tester-gtk3",
        .arg = "--csd",
        .gtk_csd_env = "1",
    },
    {
        .label = "GTK4 Libadwaita",
        .description = "GTK4 + Libadwaita (AdwApplicationWindow & AdwHeaderBar)",
        .binary = "libexec/gtk-tester-adw",
        .arg = NULL,
        .gtk_csd_env = "1",
    },
    {
        .label = "GTK4 CSD",
        .description = "Saf GTK4 — Client-Side Decorations (GtkHeaderBar)",
        .binary = "libexec/gtk-tester-gtk4",
        .arg = "--csd",
        .gtk_csd_env = "1",
    },
    {
        .label = "GTK4 SSD",
        .description = "Saf GTK4 — Server-Side Decorations (Pencere Yöneticisi Başlık Çubuğu)",
        .binary = "libexec/gtk-tester-gtk4",
        .arg = "--ssd",
        .gtk_csd_env = "0",
    },
};

static char *get_executable_dir(void) {
    char *exe_path = g_file_read_link("/proc/self/exe", NULL);
    if (exe_path == NULL) {
        return g_get_current_dir();
    }
    char *dir = g_path_get_dirname(exe_path);
    g_free(exe_path);
    return dir;
}

static void free_button_context(gpointer data, GClosure *closure) {
    (void)closure;
    g_free(data);
}

static void on_subprocess_finished(GObject *source, GAsyncResult *res, gpointer user_data) {
    (void)user_data;
    GSubprocess *proc = G_SUBPROCESS(source);
    GError *error = NULL;
    g_subprocess_wait_finish(proc, res, &error);
    if (error != NULL) {
        g_printerr("Alt süreç bekleme hatası: %s\n", error->message);
        g_error_free(error);
    }
    g_object_unref(proc);
}

static void on_option_clicked(GtkButton *button, gpointer user_data) {
    (void)button;
    ButtonContext *ctx = (ButtonContext *)user_data;
    const TestOption *opt = ctx->option;

    char *base_dir = get_executable_dir();
    char *bin_path = g_build_filename(base_dir, opt->binary, NULL);
    g_free(base_dir);

    GSubprocessLauncher *launcher = g_subprocess_launcher_new(G_SUBPROCESS_FLAGS_NONE);
    if (opt->gtk_csd_env != NULL) {
        g_subprocess_launcher_setenv(launcher, "GTK_CSD", opt->gtk_csd_env, TRUE);
    }

    const char *argv[3];
    argv[0] = bin_path;
    argv[1] = opt->arg;
    argv[2] = NULL;

    GError *error = NULL;
    GSubprocess *proc = g_subprocess_launcher_spawnv(launcher, argv, &error);
    g_object_unref(launcher);

    if (proc == NULL) {
        char *msg = g_strdup_printf("Hata (%s): %s", opt->label, error->message);
        gtk_label_set_text(ctx->status_label, msg);
        g_printerr("%s\n", msg);
        g_free(msg);
        g_error_free(error);
    } else {
        char *msg = g_strdup_printf("%s penceresi açıldı.", opt->label);
        gtk_label_set_text(ctx->status_label, msg);
        g_free(msg);
        g_subprocess_wait_async(proc, NULL, on_subprocess_finished, NULL);
    }

    g_free(bin_path);
}

static void on_activate(GtkApplication *app, gpointer user_data) {
    (void)user_data;

    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GTK Test Aracı");
    gtk_window_set_default_size(GTK_WINDOW(window), 420, 440);
    gtk_window_set_resizable(GTK_WINDOW(window), TRUE);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_set_margin_top(root, 24);
    gtk_widget_set_margin_bottom(root, 20);
    gtk_widget_set_margin_start(root, 24);
    gtk_widget_set_margin_end(root, 24);
    gtk_window_set_child(GTK_WINDOW(window), root);

    GtkWidget *title = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(title), "<span size='x-large' weight='bold'>GTK Test Menüsü</span>");
    gtk_widget_set_halign(title, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(root), title);

    GtkWidget *subtitle = gtk_label_new("Açmak istediğiniz test penceresini seçin (Saf GTK4 Arayüzü)");
    gtk_widget_add_css_class(subtitle, "dim-label");
    gtk_label_set_wrap(GTK_LABEL(subtitle), TRUE);
    gtk_label_set_justify(GTK_LABEL(subtitle), GTK_JUSTIFY_CENTER);
    gtk_box_append(GTK_BOX(root), subtitle);

    GtkWidget *sep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_append(GTK_BOX(root), sep);

    GtkWidget *buttons_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_vexpand(buttons_box, TRUE);
    gtk_widget_set_valign(buttons_box, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(root), buttons_box);

    GtkWidget *status_label = gtk_label_new("Hazır.");
    gtk_widget_add_css_class(status_label, "dim-label");
    gtk_label_set_wrap(GTK_LABEL(status_label), TRUE);
    gtk_widget_set_halign(status_label, GTK_ALIGN_CENTER);

    size_t count = sizeof(TEST_OPTIONS) / sizeof(TEST_OPTIONS[0]);
    for (size_t i = 0; i < count; i++) {
        GtkWidget *btn = gtk_button_new_with_label(TEST_OPTIONS[i].label);
        gtk_widget_set_tooltip_text(btn, TEST_OPTIONS[i].description);
        gtk_widget_set_size_request(btn, -1, 44);

        ButtonContext *ctx = g_new(ButtonContext, 1);
        ctx->option = &TEST_OPTIONS[i];
        ctx->status_label = GTK_LABEL(status_label);

        g_signal_connect_data(
            btn,
            "clicked",
            G_CALLBACK(on_option_clicked),
            ctx,
            free_button_context,
            0
        );

        gtk_box_append(GTK_BOX(buttons_box), btn);
    }

    GtkWidget *footer_sep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_append(GTK_BOX(root), footer_sep);
    gtk_box_append(GTK_BOX(root), status_label);

    char *info_str = g_strdup_printf(
        "Başlatıcı: Saf GTK %u.%u.%u (%s)",
        gtk_get_major_version(),
        gtk_get_minor_version(),
        gtk_get_micro_version(),
        G_OBJECT_TYPE_NAME(gtk_widget_get_display(window))
    );
    GtkWidget *info_label = gtk_label_new(info_str);
    gtk_widget_add_css_class(info_label, "dim-label");
    gtk_widget_set_halign(info_label, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(root), info_label);
    g_free(info_str);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("org.gtktest.launcher", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
