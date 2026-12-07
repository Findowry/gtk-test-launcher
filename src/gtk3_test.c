#include <gtk/gtk.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    bool use_csd;
} AppConfig;

static void noop_clicked(GtkWidget *widget, gpointer user_data) {
    (void)widget;
    (void)user_data;
}

static GtkWidget *make_icon_button(const char *icon_name, const char *label_text) {
    GtkWidget *btn = gtk_button_new();
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    GtkWidget *icon = gtk_image_new_from_icon_name(icon_name, GTK_ICON_SIZE_BUTTON);
    GtkWidget *label = gtk_label_new(label_text);
    gtk_widget_set_halign(box, GTK_ALIGN_CENTER);
    gtk_box_pack_start(GTK_BOX(box), icon, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), label, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(btn), box);
    g_signal_connect(btn, "clicked", G_CALLBACK(noop_clicked), NULL);
    return btn;
}

static void on_activate(GtkApplication *app, gpointer user_data) {
    const AppConfig *cfg = (const AppConfig *)user_data;

    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_default_size(GTK_WINDOW(window), 460, 360);
    gtk_window_set_decorated(GTK_WINDOW(window), TRUE);

    const char *title_text = cfg->use_csd ? "GTK3 CSD Test" : "GTK3 SSD Test";
    const char *mode_desc = cfg->use_csd
        ? "GTK3 — Client-Side Decorations (CSD)"
        : "GTK3 — Server-Side Decorations (SSD)";

    gtk_window_set_title(GTK_WINDOW(window), title_text);

    if (cfg->use_csd) {
        GtkWidget *header = gtk_header_bar_new();
        gtk_header_bar_set_title(GTK_HEADER_BAR(header), title_text);
        gtk_header_bar_set_subtitle(GTK_HEADER_BAR(header), "Client-Side Decorations");
        gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);

        GtkWidget *hdr_btn = gtk_button_new_with_label("Başlık Butonu");
        g_signal_connect(hdr_btn, "clicked", G_CALLBACK(noop_clicked), NULL);
        gtk_header_bar_pack_start(GTK_HEADER_BAR(header), hdr_btn);

        gtk_window_set_titlebar(GTK_WINDOW(window), header);
    }

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    gtk_container_set_border_width(GTK_CONTAINER(root), 20);
    gtk_container_add(GTK_CONTAINER(window), root);

    GtkWidget *heading = gtk_label_new(NULL);
    char *markup = g_markup_printf_escaped("<span size='large' weight='bold'>%s</span>", mode_desc);
    gtk_label_set_markup(GTK_LABEL(heading), markup);
    g_free(markup);
    gtk_box_pack_start(GTK_BOX(root), heading, FALSE, FALSE, 0);

    GtkWidget *sub = gtk_label_new("Aşağıdaki tüm butonlar etkisizdir (GTK görünüm ve davranış testi için).");
    gtk_style_context_add_class(gtk_widget_get_style_context(sub), "dim-label");
    gtk_label_set_line_wrap(GTK_LABEL(sub), TRUE);
    gtk_box_pack_start(GTK_BOX(root), sub, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(root), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL), FALSE, FALSE, 0);

    /* Satır 1: Temel buton stilleri */
    GtkWidget *row1 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_set_homogeneous(GTK_BOX(row1), TRUE);

    GtkWidget *btn_normal = gtk_button_new_with_label("Normal Buton");
    g_signal_connect(btn_normal, "clicked", G_CALLBACK(noop_clicked), NULL);

    GtkWidget *btn_suggested = gtk_button_new_with_label("Önerilen");
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_suggested), "suggested-action");
    g_signal_connect(btn_suggested, "clicked", G_CALLBACK(noop_clicked), NULL);

    GtkWidget *btn_destructive = gtk_button_new_with_label("Tehlikeli");
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_destructive), "destructive-action");
    g_signal_connect(btn_destructive, "clicked", G_CALLBACK(noop_clicked), NULL);

    gtk_box_pack_start(GTK_BOX(row1), btn_normal, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row1), btn_suggested, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row1), btn_destructive, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(root), row1, FALSE, FALSE, 0);

    /* Satır 2: Flat, Toggle, Disabled */
    GtkWidget *row2 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_set_homogeneous(GTK_BOX(row2), TRUE);

    GtkWidget *btn_flat = gtk_button_new_with_label("Düz Buton");
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_flat), "flat");
    g_signal_connect(btn_flat, "clicked", G_CALLBACK(noop_clicked), NULL);

    GtkWidget *btn_toggle = gtk_toggle_button_new_with_label("Aç / Kapat");
    g_signal_connect(btn_toggle, "clicked", G_CALLBACK(noop_clicked), NULL);

    GtkWidget *btn_disabled = gtk_button_new_with_label("Devre Dışı");
    gtk_widget_set_sensitive(btn_disabled, FALSE);

    gtk_box_pack_start(GTK_BOX(row2), btn_flat, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row2), btn_toggle, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row2), btn_disabled, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(root), row2, FALSE, FALSE, 0);

    /* Satır 3: İkonlu buton ve onay kutusu */
    GtkWidget *row3 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_set_homogeneous(GTK_BOX(row3), TRUE);

    GtkWidget *btn_icon = make_icon_button("emblem-default-symbolic", "İkonlu Buton");
    GtkWidget *btn_check = gtk_check_button_new_with_label("Onay Kutusu");
    gtk_widget_set_halign(btn_check, GTK_ALIGN_CENTER);
    g_signal_connect(btn_check, "toggled", G_CALLBACK(noop_clicked), NULL);

    gtk_box_pack_start(GTK_BOX(row3), btn_icon, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(row3), btn_check, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(root), row3, FALSE, FALSE, 0);

    /* Satır 4: Bağlı buton grubu (.linked) */
    GtkWidget *linked = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_style_context_add_class(gtk_widget_get_style_context(linked), "linked");
    gtk_widget_set_halign(linked, GTK_ALIGN_CENTER);

    const char *group_labels[] = { "Sol", "Orta", "Sağ" };
    for (int i = 0; i < 3; i++) {
        GtkWidget *b = gtk_button_new_with_label(group_labels[i]);
        g_signal_connect(b, "clicked", G_CALLBACK(noop_clicked), NULL);
        gtk_box_pack_start(GTK_BOX(linked), b, FALSE, FALSE, 0);
    }
    gtk_box_pack_start(GTK_BOX(root), linked, FALSE, FALSE, 0);

    char *info = g_strdup_printf(
        "GTK %u.%u.%u | Backend: %s | Mod: %s",
        gtk_get_major_version(),
        gtk_get_minor_version(),
        gtk_get_micro_version(),
        G_OBJECT_TYPE_NAME(gtk_widget_get_display(window)),
        cfg->use_csd ? "CSD" : "SSD"
    );
    GtkWidget *footer = gtk_label_new(info);
    gtk_style_context_add_class(gtk_widget_get_style_context(footer), "dim-label");
    gtk_box_pack_end(GTK_BOX(root), footer, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(root), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL), FALSE, FALSE, 0);
    g_free(info);

    gtk_widget_show_all(window);
}

int main(int argc, char **argv) {
    AppConfig cfg = { .use_csd = false };

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--csd") == 0) {
            cfg.use_csd = true;
        } else if (strcmp(argv[i], "--ssd") == 0) {
            cfg.use_csd = false;
        }
    }

    GtkApplication *app = gtk_application_new("org.gtktest.gtk3", G_APPLICATION_NON_UNIQUE);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), &cfg);
    int status = g_application_run(G_APPLICATION(app), 0, NULL);
    g_object_unref(app);
    return status;
}
