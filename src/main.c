#include <gtk/gtk.h>
#include <vte/vte.h>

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
    GtkApplication *app = gtk_application_new("org.gtk.nate", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}