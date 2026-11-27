#include "ciudad.h"
#include "ventana.h"
#include <graphics.h>
#include <stdio.h>

/*
 * COMPANERO 4: MOSTRAR LOS EDIFICIOS EN PANTALLA
 *
 * Tu tarea es mostrar todos los edificios como rectangulos. La otra persona
 * responsable de graficos mostrara el horizonte en una vista independiente.
 *
 * Que recibes? `ciudad` contiene un arreglo y su cantidad. El primer edificio
 * se consulta con ciudad->edificios[0]; sus datos son xi, xf y altura. No debes
 * modificar la ciudad. No se recibe una ruta: la vista se dibuja en pantalla.
 *
 * Biblioteca elegida: graphics.h mediante SDL_bgi 3.0.4 + SDL2 2.32.10,
 * instaladas en la carpeta `terceros/` del repositorio. No se instala nada
 * globalmente. `ventana.c` / `ventana.h` (integrador) comparten ventana fija,
 * escala proporcional, ejes, marcas y espera de tecla o cierre; consulta ese
 * archivo antes de cambiar la escala o el titulo, y coordina los cambios con
 * el companero 5.
 *
 * La funcion dibuja cada edificio, incluso cuando se superponga con otro.
 * Solo se pintan contornos, para que las superposiciones no tapen los otros
 * edificios. Incluye titulo, ejes X e Y, marcas, valores legibles y escala
 * proporcional: un ancho 4 debe verse el doble que uno de 2. Espera a que el
 * usuario termine de ver la vista y devuelve el control al menu; cerrar la
 * vista no debe cerrar todo el programa.
 *
 * Ciudad vacia: devuelve ESTADO_VACIO. Datos invalidos: ESTADO_INVALIDO.
 * Fallo al abrir o mostrar la vista: ESTADO_GRAFICO.
 * Devuelve ESTADO_OK solo despues de mostrar la vista y regresar normalmente.
 *
 * Para practicar sin esperar a gestion, abre
 * pruebas/ejemplo_grafico_edificios.c: prepara (0,2,2) y (4,5,3). Compila desde
 * la carpeta principal con la orden documentada en pruebas/LEEME.md (incluye
 * las opciones y bibliotecas de `terceros/`). Se abre una ventana: revisa
 * visualmente las dos figuras, los ejes y la escala, y consulta
 * documentacion/funciones.md y pruebas/casos.md para mas detalles.
 */
Estado graficar_edificios(const Ciudad *ciudad) {
    const int colores[6][3] = {
        {30, 75, 180}, {175, 35, 35}, {0, 120, 50},
        {140, 25, 150}, {125, 70, 0}, {0, 105, 115}
    };
    Vista vista;
    double max_x = 0, max_y = 0;
    int i;
    char etiqueta[32];

    if (ciudad->cantidad <= 0) return ESTADO_VACIO;
    if (ciudad->cantidad > MAX_EDIFICIOS) return ESTADO_INVALIDO;
    for (i = 0; i < ciudad->cantidad; i++) {
        Edificio edificio = ciudad->edificios[i];
        if (!edificio_valido(edificio)) return ESTADO_INVALIDO;
        if (edificio.xf > max_x) max_x = edificio.xf;
        if (edificio.altura > max_y) max_y = edificio.altura;
    }
    preparar_vista(&vista, max_x, max_y);
    if (!abrir_ventana("Edificios - graphics.h")) return ESTADO_GRAFICO;
    dibujar_ejes(&vista, "Edificios registrados");

    for (i = 0; i < ciudad->cantidad; i++) {
        Edificio edificio = ciudad->edificios[i];
        int izquierda = pixel_x(&vista, edificio.xi);
        int derecha = pixel_x(&vista, edificio.xf);
        int arriba = pixel_y(&vista, edificio.altura);
        setcolor(COLOR(colores[i % 6][0], colores[i % 6][1], colores[i % 6][2]));
        rectangle(izquierda, arriba, derecha, pixel_y(&vista, 0));
        snprintf(etiqueta, sizeof etiqueta, "E%d", i + 1);
        outtextxy(izquierda + 3, arriba + 4, etiqueta);
    }
    setcolor(BLACK);
    outtextxy(90, 620, "Cada contorno representa un edificio. E = numero del listado.");
    esperar_y_ocultar();
    return ESTADO_OK;
}
