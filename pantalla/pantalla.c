/*
 * Pantalla de la mitad izquierda: junta los datos del teclado y se los pasa
 * a dibujo.c, que es el que define cómo se ve.
 *
 * Se actualiza solo cuando algo cambia (capa, batería, conexión), para no gastar batería.
 */

#include <zephyr/kernel.h>
#include <zmk/battery.h>
#include <zmk/ble.h>
#include <zmk/display.h>
#include <zmk/display/status_screen.h>
#include <zmk/endpoints.h>
#include <zmk/event_manager.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/events/usb_conn_state_changed.h>
#include <zmk/keymap.h>
#include <zmk/split/central.h>
#include <zmk/usb.h>

#include "dibujo.h"

static struct datos_pantalla datos = {
    .capa = "",
    .capas_total = ZMK_KEYMAP_LAYERS_LEN,
    .perfil_bt = 1,
};

// --- Baterías ---------------------------------------------------------------

struct estado_bateria {
    uint8_t izquierda;
    uint8_t derecha;
    bool cargando;
};

static struct estado_bateria leer_bateria(const zmk_event_t *evento) {
    struct estado_bateria estado = {
        .izquierda = zmk_battery_state_of_charge(),
        .cargando = zmk_usb_is_powered(),
    };
    // Si la derecha no está conectada, queda en 0 y se muestra "--".
    zmk_split_central_get_peripheral_battery_level(0, &estado.derecha);
    return estado;
}

static void mostrar_bateria(struct estado_bateria estado) {
    datos.bateria_izq = estado.izquierda;
    datos.bateria_der = estado.derecha;
    datos.cargando = estado.cargando;
    dibujo_actualizar(&datos);
}

ZMK_DISPLAY_WIDGET_LISTENER(pantalla_bateria, struct estado_bateria, mostrar_bateria, leer_bateria)
ZMK_SUBSCRIPTION(pantalla_bateria, zmk_battery_state_changed);
ZMK_SUBSCRIPTION(pantalla_bateria, zmk_peripheral_battery_state_changed);
ZMK_SUBSCRIPTION(pantalla_bateria, zmk_usb_conn_state_changed);

// --- Conexión (USB o Bluetooth) ---------------------------------------------

struct estado_conexion {
    enum conexion conexion;
    int perfil;
};

static struct estado_conexion leer_conexion(const zmk_event_t *evento) {
    struct estado_conexion estado = {.perfil = zmk_ble_active_profile_index() + 1};

    if (zmk_endpoints_selected().transport == ZMK_TRANSPORT_USB) {
        estado.conexion = CONEXION_USB;
    } else if (zmk_ble_active_profile_is_open()) {
        estado.conexion = CONEXION_BT_SIN_EMPAREJAR;
    } else if (zmk_ble_active_profile_is_connected()) {
        estado.conexion = CONEXION_BT_CONECTADO;
    } else {
        estado.conexion = CONEXION_BT_DESCONECTADO;
    }
    return estado;
}

static void mostrar_conexion(struct estado_conexion estado) {
    datos.conexion = estado.conexion;
    datos.perfil_bt = estado.perfil;
    dibujo_actualizar(&datos);
}

ZMK_DISPLAY_WIDGET_LISTENER(pantalla_conexion, struct estado_conexion, mostrar_conexion,
                            leer_conexion)
ZMK_SUBSCRIPTION(pantalla_conexion, zmk_endpoint_changed);
ZMK_SUBSCRIPTION(pantalla_conexion, zmk_ble_active_profile_changed);
ZMK_SUBSCRIPTION(pantalla_conexion, zmk_usb_conn_state_changed);

// --- Capa activa ------------------------------------------------------------

struct estado_capa {
    const char *nombre;
    int numero;
};

static struct estado_capa leer_capa(const zmk_event_t *evento) {
    zmk_keymap_layer_index_t indice = zmk_keymap_highest_layer_active();
    // El nombre sale de "display-name", en corne.keymap.
    return (struct estado_capa){
        .nombre = zmk_keymap_layer_name(zmk_keymap_layer_index_to_id(indice)),
        .numero = indice};
}

static void mostrar_capa(struct estado_capa estado) {
    datos.capa = estado.nombre ? estado.nombre : "?";
    datos.capa_numero = estado.numero;
    dibujo_actualizar(&datos);
}

ZMK_DISPLAY_WIDGET_LISTENER(pantalla_capa, struct estado_capa, mostrar_capa, leer_capa)
ZMK_SUBSCRIPTION(pantalla_capa, zmk_layer_state_changed);

// --- Inicio (ZMK llama a esta función al prender la pantalla) ---------------

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *pantalla = lv_obj_create(NULL);

    dibujo_iniciar(pantalla);
    pantalla_bateria_init();
    pantalla_conexion_init();
    pantalla_capa_init();

    return pantalla;
}
