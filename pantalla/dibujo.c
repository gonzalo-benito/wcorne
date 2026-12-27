/*
 * Cómo se ve la pantalla. Para cambiar el diseño, este es el archivo.
 * Los íconos están en iconos.h.
 *
 * La pantalla está parada: mide 68 de ancho por 160 de alto (en píxeles).
 * La posición (0, 0) es la esquina de arriba a la izquierda.
 *
 *     0  ┌───────────┐
 *        │ [BT] 1  ∞ │  conexión y número de dispositivo (1 a 5)
 *    37  │    /\     │
 *        │   /  \    │  una placa por capa: la de abajo es Base
 *        │   \\//    │  y la rellena es la activa
 *   112  │   LOWER   │  nombre de la capa
 *   145  │ [▓▓] [▓▓] │  baterías: mitad izquierda y mitad derecha
 *   160  └───────────┘
 *
 * Basado en el diseño de https://github.com/am/nice-view-strata (licencia MIT,
 * ver LICENCIA-strata.txt).
 */

#include "dibujo.h"
#include "iconos.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define ANCHO 68
#define ALTO 160

// Ojo: esta pantalla muestra los colores al revés ("white" se ve negro).
// Para tener fondo claro y dibujo oscuro, intercambiar estos dos.
#define FONDO lv_color_white() // se ve negro
#define TINTA lv_color_black() // se ve blanco

// Espacio libre en los cuatro bordes.
#define MARGEN 5

// Dibujo en un lienzo parado y después lo giro, porque para el
// teclado la pantalla está acostada (160 de ancho por 68 de alto).
static lv_color_t parado[ANCHO * ALTO];
static lv_color_t acostado[ALTO * ANCHO];
static lv_obj_t *lienzo;
static lv_obj_t *lienzo_final;

// ---------------------------------------------------------------------------
// Herramientas de dibujo
// ---------------------------------------------------------------------------

static void punto(int x, int y, lv_color_t color) {
    if (x >= 0 && x < ANCHO && y >= 0 && y < ALTO) {
        parado[y * ANCHO + x] = color;
    }
}

static void icono(int x, int y, const char *const filas[]) {
    for (int f = 0; filas[f] != NULL; f++) {
        for (int c = 0; filas[f][c] != '\0'; c++) {
            if (filas[f][c] == '#') {
                punto(x + c, y + f, TINTA);
            }
        }
    }
}

static void rectangulo(int x, int y, int ancho, int alto, lv_color_t color) {
    for (int f = 0; f < alto; f++) {
        for (int c = 0; c < ancho; c++) {
            punto(x + c, y + f, color);
        }
    }
}

// Escribe centrado entre x y x + ancho. La letra mide 8 de alto.
static void texto(int x, int y, int ancho, int separacion, const char *contenido) {
    lv_draw_label_dsc_t estilo;
    lv_draw_label_dsc_init(&estilo);
    estilo.font = &lv_font_unscii_8;
    estilo.color = TINTA;
    estilo.align = LV_TEXT_ALIGN_CENTER;
    estilo.letter_space = separacion;
    lv_canvas_draw_text(lienzo, x, y, ancho, &estilo, contenido);
}

// Estira al doble de alto lo que esté escrito en y (para el número de Bluetooth).
static void estirar(int x, int y, int ancho) {
    for (int f = 7; f >= 0; f--) {
        for (int c = x; c < x + ancho; c++) {
            lv_color_t color = parado[(y + f) * ANCHO + c];
            punto(c, y + f * 2, color);
            punto(c, y + f * 2 + 1, color);
        }
    }
}

// ---------------------------------------------------------------------------
// Partes de la pantalla
// ---------------------------------------------------------------------------

static void dibujar_conexion(const struct datos_pantalla *d) {
    const int cadena_x = ANCHO - MARGEN - 21; // la cadena mide 21 de ancho

    if (d->conexion == CONEXION_USB) {
        icono(MARGEN, MARGEN, ICONO_USB);
        icono(cadena_x, MARGEN + 6, ICONO_CONECTADO);
        return;
    }

    char dispositivo[4];
    snprintf(dispositivo, sizeof(dispositivo), "%d", d->perfil_bt);
    icono(MARGEN, MARGEN, ICONO_BLUETOOTH);
    // Con + 1, el número queda centrado con el ícono de al lado.
    texto(MARGEN + 16, MARGEN + 1, 10, 0, dispositivo);
    estirar(MARGEN + 16, MARGEN + 1, 10);

    if (d->conexion == CONEXION_BT_CONECTADO) {
        icono(cadena_x, MARGEN + 6, ICONO_CONECTADO);
    } else if (d->conexion == CONEXION_BT_DESCONECTADO) {
        icono(cadena_x, MARGEN + 4, ICONO_DESCONECTADO);
    } else {
        icono(cadena_x, MARGEN + 6, ICONO_EMPAREJANDO);
    }
}

// --- Placas: rombos del doble de ancho que de alto (56 x 28) ---

#define PLACA_ALTO 28
#define PLACA_DISTANCIA 11 // cuánto se separa una de otra

// Medio ancho del rombo en cada fila. El borde baja 1 píxel cada 2, así queda parejo.
static int medio_ancho(int fila) {
    if (fila < 0 || fila >= PLACA_ALTO) {
        return 0;
    }
    return fila < PLACA_ALTO / 2 ? 2 * (fila + 1) : 2 * (PLACA_ALTO - fila);
}

// activa = rellena. La de más arriba va a rayas, y el resto solo con el contorno.
static void placa(int arriba, bool activa, bool ultima) {
    for (int fila = 0; fila < PLACA_ALTO; fila++) {
        int medio = medio_ancho(fila);
        int hueco = LV_MIN(medio_ancho(fila - 2), medio_ancho(fila + 2));
        for (int dx = -medio; dx < medio; dx++) {
            int distancia = dx < 0 ? -dx - 1 : dx;
            bool pintar = activa || (ultima ? fila % 2 == 0 : distancia >= hueco);
            punto(ANCHO / 2 + dx, arriba + fila, pintar ? TINTA : FONDO);
        }
    }
}

static void dibujar_capas(const struct datos_pantalla *d) {
    // De abajo hacia arriba, para que cada placa tape a la anterior.
    int total = LV_MIN(d->capas_total, 4);
    for (int i = 0; i < total; i++) {
        placa(70 - i * PLACA_DISTANCIA, i == d->capa_numero, i == total - 1);
    }

    char nombre[8] = "";
    for (int i = 0; i < 7 && d->capa[i] != '\0'; i++) {
        nombre[i] = toupper((unsigned char)d->capa[i]);
        nombre[i + 1] = '\0';
    }
    texto(0, 112, ANCHO, 1, nombre);
}

#define BATERIA_ANCHO 22
#define BATERIA_ALTO 10

// Batería con cinco celdas, 20% cada una. Vacía del todo = no se sabe (no está conectada).
static void dibujar_bateria(int x, uint8_t porcentaje, bool cargando) {
    const int y = ALTO - MARGEN - BATERIA_ALTO;
    icono(x, y, ICONO_BATERIA);

    if (cargando) {
        // Borro alrededor del rayo, para que se distinga del contorno.
        rectangulo(x + 9, y, 3, 3, FONDO);
        rectangulo(x + 8, y + 7, 3, 3, FONDO);
        icono(x + 6, y - 1, ICONO_RAYO);
    } else {
        int celdas = (LV_MIN(porcentaje, 100) + 19) / 20;
        for (int i = 0; i < celdas; i++) {
            rectangulo(x + 3 + i * 3, y + 3, 2, 4, TINTA);
        }
    }
}

// Gira el dibujo un cuarto de vuelta: lo de arriba queda a la derecha.
static void girar(void) {
    for (int y = 0; y < ALTO; y++) {
        for (int x = 0; x < ANCHO; x++) {
            acostado[x * ALTO + (ALTO - 1 - y)] = parado[y * ANCHO + x];
        }
    }
    lv_obj_invalidate(lienzo_final);
}

// ---------------------------------------------------------------------------
// Lo que usa pantalla.c
// ---------------------------------------------------------------------------

void dibujo_iniciar(lv_obj_t *pantalla) {
    lienzo = lv_canvas_create(pantalla);
    lv_canvas_set_buffer(lienzo, parado, ANCHO, ALTO, LV_IMG_CF_TRUE_COLOR);
    lv_obj_add_flag(lienzo, LV_OBJ_FLAG_HIDDEN);

    lienzo_final = lv_canvas_create(pantalla);
    lv_canvas_set_buffer(lienzo_final, acostado, ALTO, ANCHO, LV_IMG_CF_TRUE_COLOR);
    lv_obj_align(lienzo_final, LV_ALIGN_TOP_LEFT, 0, 0);
}

void dibujo_actualizar(const struct datos_pantalla *d) {
    lv_canvas_fill_bg(lienzo, FONDO, LV_OPA_COVER);

    dibujar_conexion(d);
    dibujar_capas(d);
    dibujar_bateria(MARGEN, d->bateria_izq, d->cargando);
    dibujar_bateria(ANCHO - MARGEN - BATERIA_ANCHO, d->bateria_der, false);

    girar();
}
