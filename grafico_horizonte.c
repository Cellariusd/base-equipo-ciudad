#include "ciudad.h"
#include "ventana.h"
#include <graphics.h>
#include <math.h>

/*
 * COMPANERO 5: MOSTRAR EL HORIZONTE EN PANTALLA
 *
 * Tu tarea es dibujar el perfil visible de la ciudad en una vista distinta de
 * la de los edificios. No calculas el horizonte: recibes los tramos ya listos.
 *
 * Que recibes? `horizonte` contiene un arreglo de segmentos y su cantidad.
 * Cada tramo tiene inicio, fin y altura. Consultalo sin modificarlo. No se
 * recibe una ruta de archivo: la vista se muestra directamente en pantalla.
 *
 * Biblioteca elegida: graphics.h mediante SDL_bgi 3.0.4 + SDL2 2.32.10,
 * instaladas en la carpeta `terceros/` del repositorio. `ventana.c` /
 * `ventana.h` (integrador) comparten ventana fija, escala proporcional, ejes,
 * marcas y espera de tecla o cierre; coordina cualquier cambio de escala o
 * titulo con el companero 4 y el integrador.
 *
 * Representa las subidas y las bajadas con lineas, e incluye los huecos de
 * altura 0 (el perfil baja al eje X). Titulo, ejes X e Y, marcas y valores
 * legibles. La escala es proporcional a la de la vista de edificios. El usuario
 * debe poder terminar de ver la ventana y regresar al menu, sin cerrar todo el
 * programa.
 *
 * Horizonte vacio: ESTADO_VACIO; datos invalidos: ESTADO_INVALIDO; fallo de la
 * vista: ESTADO_GRAFICO. Al mostrar y regresar: ESTADO_OK.
 *
 * Para probar sin esperar al algoritmo abre
 * pruebas/ejemplo_grafico_horizonte.c. Sus segmentos temporales son:
 *     (0,2,2), (2,4,0), (4,5,3)
 * El perfil baja al eje X entre x=2 y x=4 y luego vuelve a subir. Compila desde
 * la carpeta principal con la orden documentada en pruebas/LEEME.md (incluye
 * las opciones y bibliotecas de `terceros/`). Revisa la ventana y consulta
 * pruebas/casos.md.
 */
Estado graficar_horizonte(const Horizonte *horizonte) {
    Vista vista;
    double max_x, max_y = 0, anterior = 0;
    int i;

    if (horizonte->cantidad <= 0) return ESTADO_VACIO;
    if (horizonte->cantidad > MAX_SEGMENTOS) return ESTADO_INVALIDO;
    for (i = 0; i < horizonte->cantidad; i++) {
        Segmento tramo = horizonte->segmentos[i];
        if (!isfinite(tramo.inicio) || !isfinite(tramo.fin) || !isfinite(tramo.altura) ||
            tramo.inicio < 0 || tramo.fin <= tramo.inicio || tramo.altura < 0 ||
            (i > 0 && tramo.inicio != horizonte->segmentos[i - 1].fin)) {
            return ESTADO_INVALIDO;
        }
        if (tramo.altura > max_y) max_y = tramo.altura;
    }
    max_x = horizonte->segmentos[horizonte->cantidad - 1].fin;
    if (max_y <= 0) return ESTADO_VACIO;
    preparar_vista(&vista, max_x, max_y);
    if (!abrir_ventana("Horizonte - graphics.h")) return ESTADO_GRAFICO;
    dibujar_ejes(&vista, "Horizonte visible");
    setcolor(RED);
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    for (i = 0; i < horizonte->cantidad; i++) {
        Segmento tramo = horizonte->segmentos[i];
        int x_inicial = pixel_x(&vista, tramo.inicio);
        int x_final = pixel_x(&vista, tramo.fin);
        int y_actual = pixel_y(&vista, tramo.altura);
        line(x_inicial, pixel_y(&vista, anterior), x_inicial, y_actual);
        line(x_inicial, y_actual, x_final, y_actual);
        anterior = tramo.altura;
    }
    line(pixel_x(&vista, max_x), pixel_y(&vista, anterior),
         pixel_x(&vista, max_x), pixel_y(&vista, 0));
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);
    setcolor(BLACK);
    outtextxy(90, 620, "Perfil visible: los tramos sobre el eje X son espacios vacios.");
    esperar_y_ocultar();
    return ESTADO_OK;
}
