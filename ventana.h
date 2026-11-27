#ifndef VENTANA_H
#define VENTANA_H

/* Vista transforma coordenadas de la ciudad a pixeles en una ventana fija. */
typedef struct {
    double max_x;
    double max_y;
    double referencia;
    double escala;
} Vista;

int abrir_ventana(const char *titulo);
void preparar_vista(Vista *vista, double max_x, double max_y);
int pixel_x(const Vista *vista, double x);
int pixel_y(const Vista *vista, double y);
void dibujar_ejes(const Vista *vista, const char *titulo);
void esperar_y_ocultar(void);
void cerrar_ventana(void);

#endif
