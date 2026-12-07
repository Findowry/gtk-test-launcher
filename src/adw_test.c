#include <adwaita.h>

static void noop_clicked(GtkWidget *widget, gpointer user_data) {
    (void)widget;
    (void)user_data;
}

static void on_activate(GtkApplication *app, gpointer user_data) {
    (void)user_data;

    GtkWidget *window = adw_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GTK4 Libadwaita Test");
    gtk_window_set_default_size(GTK_WINDOW(window), 460, 410);

    GtkWidget *toolbar_view = adw_toolbar_view_new();
    adw_application_window_set_content(ADW_APPLICATION_WINDOW(window), toolbar_view);

    GtkWidget *header = adw_header_bar_new();
    GtkWidget *win_title = adw_window_title_new("GTK4 Libadwaita Test", "AdwApplicationWindow");
    adw_header_bar_set_title_widget(ADW_HEADER_BAR(header), win_title);

    GtkWidget *hdr_btn = gtk_button_new_with_label("Başlık Butonu");
    g_signal_connect(hdr_btn, "clicked", G_CALLBACK(noop_clicked), NULL);
    adw_header_bar_pack_start(ADW_HEADER_BAR(header), hdr_btn);

    adw_toolbar_view_add_top_bar(ADW_TOOLBAR_VIEW(toolbar_view), header);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    gtk_widget_set_margin_top(root, 20);
    gtk_widget_set_margin_bottom(root, 18);
    gtk_widget_set_margin_start(root, 20);
    gtk_widget_set_margin_end(root, 20);
    adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbar_view), root);

    GtkWidget *heading = gtk_label_new("GTK4 — Libadwaita");
    gtk_widget_add_css_class(heading, "title-2");
    gtk_widget_set_halign(heading, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(root), heading);

    GtkWidget *sub = gtk_label_new("Aşağıdaki tüm butonlar etkisizdir (Libadwaita görünüm ve davranış testi için).");
    gtk_widget_add_css_class(sub, "dim-label");
    gtk_label_set_wrap(GTK_LABEL(sub), TRUE);
    gtk_label_set_justify(GTK_LABEL(sub), GTK_JUSTIFY_CENTER);
    gtk_box_append(GTK_BOX(root), sub);

    gtk_box_append(GTK_BOX(root), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL));

    /* Satır 1: Temel buton stilleri */
    GtkWidget *row1 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_set_homogeneous(GTK_BOX(row1), TRUE);

    GtkWidget *btn_normal = gtk_button_new_with_label("Normal Buton");
    g_signal_connect(btn_normal, "clicked", G_CALLBACK(noop_clicked), NULL);

    GtkWidget *btn_suggested = gtk_button_new_with_label("Önerilen");
    gtk_widget_add_css_class(btn_suggested, "suggested-action");
    g_signal_connect(btn_suggested, "clicked", G_CALLBACK(noop_clicked), NULL);

    GtkWidget *btn_destructive = gtk_button_new_with_label("Tehlikeli");
    gtk_widget_add_css_class(btn_destructive, "destructive-action");
    g_signal_connect(btn_destructive, "clicked", G_CALLBACK(noop_clicked), NULL);

    gtk_box_append(GTK_BOX(row1), btn_normal);
    gtk_box_append(GTK_BOX(row1), btn_suggested);
    gtk_box_append(GTK_BOX(row1), btn_destructive);
    gtk_box_append(GTK_BOX(root), row1);

    /* Satır 2: Flat, Toggle, Disabled */
    GtkWidget *row2 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_set_homogeneous(GTK_BOX(row2), TRUE);

    GtkWidget *btn_flat = gtk_button_new_with_label("Düz Buton");
    gtk_widget_add_css_class(btn_flat, "flat");
    g_signal_connect(btn_flat, "clicked", G_CALLBACK(noop_clicked), NULL);

    GtkWidget *btn_toggle = gtk_toggle_button_new_with_label("Aç / Kapat");
    g_signal_connect(btn_toggle, "clicked", G_CALLBACK(noop_clicked), NULL);

    GtkWidget *btn_disabled = gtk_button_new_with_label("Devre Dışı");
    gtk_widget_set_sensitive(btn_disabled, FALSE);

    gtk_box_append(GTK_BOX(row2), btn_flat);
    gtk_box_append(GTK_BOX(row2), btn_toggle);
    gtk_box_append(GTK_BOX(row2), btn_disabled);
    gtk_box_append(GTK_BOX(root), row2);

    /* Satır 3: AdwButtonContent ikonlu buton ve onay kutusu */
    GtkWidget *row3 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_set_homogeneous(GTK_BOX(row3), TRUE);

    GtkWidget *btn_icon = gtk_button_new();
    GtkWidget *btn_content = adw_button_content_new();
    adw_button_content_set_icon_name(ADW_BUTTON_CONTENT(btn_content), "emblem-default-symbolic");
    adw_button_content_set_label(ADW_BUTTON_CONTENT(btn_content), "İkonlu Buton");
    gtk_button_set_child(GTK_BUTTON(btn_icon), btn_content);
    g_signal_connect(btn_icon, "clicked", G_CALLBACK(noop_clicked), NULL);

    GtkWidget *btn_check = gtk_check_button_new_with_label("Onay Kutusu");
    gtk_widget_set_halign(btn_check, GTK_ALIGN_CENTER);
    g_signal_connect(btn_check, "toggled", G_CALLBACK(noop_clicked), NULL);

    gtk_box_append(GTK_BOX(row3), btn_icon);
    gtk_box_append(GTK_BOX(row3), btn_check);
    gtk_box_append(GTK_BOX(root), row3);

    /* Satır 4: Libadwaita Pill butonu + Bağlı buton grubu */
    GtkWidget *row4 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_halign(row4, GTK_ALIGN_CENTER);

    GtkWidget *btn_pill = gtk_button_new_with_label("Pill Buton");
    gtk_widget_add_css_class(btn_pill, "pill");
    gtk_widget_add_css_class(btn_pill, "suggested-action");
    g_signal_connect(btn_pill, "clicked", G_CALLBACK(noop_clicked), NULL);
    gtk_box_append(GTK_BOX(row4), btn_pill);

    GtkWidget *linked = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_add_css_class(linked, "linked");
    const char *group_labels[] = { "Sol", "Orta", "Sağ" };
    for (int i = 0; i < 3; i++) {
        GtkWidget *b = gtk_button_new_with_label(group_labels[i]);
        g_signal_connect(b, "clicked", G_CALLBACK(noop_clicked), NULL);
        gtk_box_append(GTK_BOX(linked), b);
    }
    gtk_box_append(GTK_BOX(row4), linked);
    gtk_box_append(GTK_BOX(root), row4);

    GtkWidget *spacer = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_vexpand(spacer, TRUE);
    gtk_box_append(GTK_BOX(root), spacer);

    gtk_box_append(GTK_BOX(root), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL));

    char *info = g_strdup_printf(
        "GTK %u.%u.%u + Libadwaita %u.%u.%u | Backend: %s",
        gtk_get_major_version(),
        gtk_get_minor_version(),
        gtk_get_micro_version(),
        adw_get_major_version(),
        adw_get_minor_version(),
        adw_get_micro_version(),
        G_OBJECT_TYPE_NAME(gtk_widget_get_display(window))
    );
    GtkWidget *footer = gtk_label_new(info);
    gtk_widget_add_css_class(footer, "dim-label");
    gtk_widget_set_halign(footer, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(root), footer);
    g_free(info);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    AdwApplication *app = adw_application_new("org.gtktest.adw", G_APPLICATION_NON_UNIQUE);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), 0, NULL);
    g_object_unref(app);
    return status;
}
