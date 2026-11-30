#include "gio/gio.h"
#include <gtk/gtk.h>
#include <vte/vte.h>

static gboolean on_f11(GtkWidget *widget, GVariant *args, gpointer user_data)
{
    GtkWindow *window = GTK_WINDOW(user_data);

    if (gtk_window_is_fullscreen(window))
        gtk_window_unfullscreen(window);
    else
        gtk_window_fullscreen(window);

    return TRUE;
}

static void on_child_exited(VteTerminal *term, int status, gpointer data)
{
    gtk_window_close(GTK_WINDOW(data));
}

static void activate(GtkApplication *app, gpointer user_data)
{
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Nate");
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);

    GtkWidget *term = vte_terminal_new();
    gtk_window_set_child(GTK_WINDOW(window), term);

    PangoFontDescription *font = pango_font_description_from_string("Fira Code,Fira Code SemiBold 18");
    vte_terminal_set_font(VTE_TERMINAL(term), font);
    pango_font_description_free(font);

    GtkEventController *controller = gtk_shortcut_controller_new();
    gtk_event_controller_set_propagation_phase(controller, GTK_PHASE_CAPTURE);
    gtk_shortcut_controller_set_scope(GTK_SHORTCUT_CONTROLLER(controller),
        GTK_SHORTCUT_SCOPE_GLOBAL);

    GtkShortcut *shortcut = gtk_shortcut_new (gtk_keyval_trigger_new(GDK_KEY_F11, 0),
        gtk_callback_action_new(on_f11, window, NULL));

    gtk_shortcut_controller_add_shortcut(GTK_SHORTCUT_CONTROLLER(controller), shortcut);
    gtk_widget_add_controller(window, controller);

    const char *shell = g_getenv("SHELL");
    if (!shell) shell = "/bin/bash";
    char *argv[] = {
        (char *)shell,
        NULL
    };

    vte_terminal_spawn_async(
        VTE_TERMINAL(term),
        VTE_PTY_DEFAULT,
        NULL,
        argv,
        NULL,
        G_SPAWN_DEFAULT,
        NULL,
        NULL,
        NULL,
        -1,
        NULL,
        NULL,
        NULL
    );

    g_signal_connect(term, "child-exited", G_CALLBACK(on_child_exited), window);
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv)
{
    GtkApplication *app = gtk_application_new("org.nate.nate", G_APPLICATION_NON_UNIQUE);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}