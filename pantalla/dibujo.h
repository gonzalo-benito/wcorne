// Datos que muestra la pantalla. Los junta pantalla.c y los dibuja dibujo.c.
#pragma once

#include <lvgl.h>
#include <stdbool.h>
#include <stdint.h>

enum conexion {
    CONEXION_USB,
    CONEXION_BT_CONECTADO,
    CONEXION_BT_DESCONECTADO,
    CONEXION_BT_SIN_EMPAREJAR,
};

struct datos_pantalla {
    enum conexion conexion;
    int perfil_bt;          // 1 a 5
    uint8_t bateria_izq;    // en %
    uint8_t bateria_der;    // en %. 0 = no se sabe (la derecha no está conectada)
    bool cargando;          // la mitad izquierda está enchufada por USB
    const char *capa;       // "Base", "Lower"...
    int capa_numero;        // 0 = Base
    int capas_total;
};

// Prepara los lienzos (una sola vez, al arrancar).
void dibujo_iniciar(lv_obj_t *pantalla);

// Dibuja todo de nuevo con estos datos.
void dibujo_actualizar(const struct datos_pantalla *datos);
