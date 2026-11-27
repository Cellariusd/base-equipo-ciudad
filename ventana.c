#include "ventana.h"
#include <graphics.h>
#include <stdio.h>
#include <string.h>

static int ventana_iniciada = 0;
static int identificador = -1;

int abrir_ventana(const char *titulo) {
    char nombre[128];
    snprintf(nombre, sizeof nombre, "%s", titulo);
    if (ventana_iniciada == 0) {
        identificador = initwindow(1100, 700, nombre);
        if (identificador < 0) return 0;
        ventana_iniciada = 1;
    } else {
        setgraphmode(0);
        setwintitle(identificador, nombre);
    }
    setbkcolor(WHITE);
    cleardevice();
    return 1;
}

void preparar_vista(Vista *vista, double max_x, double max_y) {
    vista->max_x = max_x;
    vista->max_y = max_y;
    vista->referencia = max_x;
    if (max_y > max_x) vista->referencia = max_y;
    vista->escala = 850;
    if ((max_y / vista->referencia) * vista->escala > 440) {
        vista->escala = 440 / (max_y / vista->referencia);
    }
}

int pixel_x(const Vista *vista, double x) {
    return 90 + (int)((x / vista->referencia) * vista->escala + 0.5);
}

int pixel_y(const Vista *vista, double y) {
    return 570 - (int)((y / vista->referencia) * vista->escala + 0.5);
}

void dibujar_ejes(const Vista *vista, const char *titulo) {
    char texto[128];
    int i;
    setcolor(BLACK);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    snprintf(texto, sizeof texto, "%s", titulo);
    outtextxy(90, 22, texto);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(35, 60, "Altura (Y)");
    outtextxy(960, 605, "X");
    line(90, 80, 90, 570);
    line(90, 570, 970, 570);
    for (i = 0; i <= 5; i++) {
        double x = vista->max_x * i / 5;
        double y = vista->max_y * i / 5;
        int px = pixel_x(vista, x);
        int py = pixel_y(vista, y);
        line(px, 570, px, 575);
        line(85, py, 90, py);
        snprintf(texto, sizeof texto, "%.4g", x);
        outtextxy(px - 10, 585, texto);
        snprintf(texto, sizeof texto, "%.4g", y);
        outtextxy(20, py - 4, texto);
    }
    outtextxy(90, 650, "Pulsa una tecla o cierra la ventana para continuar.");
}

void esperar_y_ocultar(void) {
    refresh();
    getch();
    /* Reutilizar la ventana permite mostrar ambos graficos varias veces. */
    restorecrtmode();
}

void cerrar_ventana(void) {
    if (ventana_iniciada == 1) {
        closegraph();
        ventana_iniciada = 0;
    }
}
