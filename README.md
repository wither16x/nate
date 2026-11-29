# Nate

A small terminal emulator I wrote for my personal use using GTK4 and VTE.  
Nothing technically impressing but I just wanted to have my own terminal emulator.

Compilation:

```sh
gcc -o nate main.c $(pkg-config --cflags --libs gtk4 vte-2.91-gtk4)
```