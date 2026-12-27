# Ideas para más adelante

Cosas que se pueden hacer con el Corne y todavía no están hechas:

1. [Proyectos](#proyectos): cosas que quiero hacer y que llevan algo de trabajo.
2. [Teclas que se pueden agregar](#teclas-que-se-pueden-agregar): no las incluí, pero alcanza con una línea.
3. [Lo que usa la comunidad](#lo-que-usa-la-comunidad): costumbres de otros usuarios, por si algún día quiero probar.

# Proyectos

## Controlar el monitor desde el teclado

**Qué quiero:** subir y bajar el brillo del monitor externo (y quizás otros ajustes, como el contraste).

**Qué hay que saber:** las teclas de brillo comunes suelen cambiar solo la pantalla de la notebook. Para un monitor externo hace falta un programa en Windows que le hable al monitor (por DDC/CI, que tiene que estar activado en el menú del monitor). Eso ya funciona: [cambiar-compu.ahk](windows/cambiar-compu.ahk) usa ControlMyMonitor para cambiar la entrada del monitor, y con el mismo programa se puede cambiar el brillo.

**Cómo podría ser:**
1. Instalar un programa como [Twinkle Tray](https://twinkletray.com) y configurarle atajos de teclado para el brillo.
2. Poner esos atajos en el Corne. Lugar posible: Raise + R (bajar) y Raise + T (subir), al lado del volumen. El `%` que está en la T también está en Lower + R.

Para la pantalla de la notebook no hace falta ningún programa: alcanza con `&kp C_BRI_DN` y `&kp C_BRI_UP`.

## Probar otra pantalla

Ya tengo una propia (ver [GUIA.md](GUIA.md#la-pantalla)). Si algún día quiero cambiarla, hay más diseños en [nice-shield-collection](https://github.com/whoop-t/nice-shield-collection). Los que más me gustaron:

- [nice-view-strata](https://github.com/am/nice-view-strata): en este está basada la mía. En la mitad derecha tiene olas animadas, que no agregué.
- [nice-view-elemental](https://github.com/kevinpastor/nice-view-elemental): el nombre de la capa en letras enormes.
- [nice-view-gem](https://github.com/M165437/nice-view-gem): velocidad de escritura y un cristal animado.

La mayoría muestra solo la batería de la mitad donde está la pantalla, y las animaciones gastan más batería. Tienen que ser para ZMK v0.3.

# Teclas que se pueden agregar

No están en el teclado para mantenerlo simple. Para agregar una, reemplazo un `&none` de [config/corne.keymap](config/corne.keymap) por el código de la tabla (y actualizo el dibujo en comentarios). Hay lugares libres en las tres capas: son las teclas vacías del [dibujo](keymap-drawer/corne.svg).

Todas compilan con este firmware, pero no las probé en el teclado.

## Windows

| Qué hace | Código | Cómo lo hago hoy |
|----------|--------|------------------|
| Captura de una parte de la pantalla | `&kp LG(LS(S))` | Win + Shift + S |
| Imprimir pantalla | `&kp PSCRN` | no está |
| Historial del portapapeles | `&kp LG(V)` | Win + V |
| Emojis | `&kp LG(DOT)` | Win + . |
| Bloquear la PC | `&kp LG(L)` | Win + L |
| Escritorio virtual anterior / siguiente | `&kp LG(LC(LEFT))` / `&kp LG(LC(RIGHT))` | Raise + Z + Ctrl + ← / → |
| Administrador de tareas | `&kp LC(LS(ESC))` | Ctrl + Shift + Esc |
| Calculadora | `&kp C_AL_CALC` | no está |
| Menú contextual (clic derecho) | `&kp K_APP` | Shift + F10 |
| Insert | `&kp INS` | no está (la reemplacé por AltGr) |
| Brillo de la notebook, bajar / subir | `&kp C_BRI_DN` / `&kp C_BRI_UP` | no está |

## Teclado y Bluetooth

| Qué hace | Código | Para tener en cuenta |
|----------|--------|----------------------|
| Prender y apagar la pantalla | `&ext_power EP_TOG` | Estaba en el teclado del vendedor y la saqué. Ahorra batería. **Queda guardado**: si la apago, sigue apagada aunque reinicie o instale otro firmware. Necesita la línea `#include <dt-bindings/zmk/ext_power.h>` arriba del archivo. |
| Ir directo a otro dispositivo Bluetooth | `&bt BT_SEL 2`, `&bt BT_SEL 3`… (hasta 4) | PC1 y PC2 ya están en Extra. Esto es para sumar un tercero, como el celular. |
| Elegir entre cable y Bluetooth | `&out OUT_TOG` | Sirve si está enchufado a una computadora y quiero escribir en otra. Necesita `#include <dt-bindings/zmk/outputs.h>`. |
| Borrar todos los emparejamientos | `&bt BT_CLR_ALL` | Hay que volver a emparejar todo. |
| Modo instalación, sin tocar el botón reset | `&bootloader` | Afecta a la mitad donde está la tecla: hace falta una en cada lado. |

# Lo que usa la comunidad

Lo encontré en configuraciones públicas y blogs de otros usuarios. No es un ranking: cada uno arma el suyo.

| Idea | Qué es | ¿Me sirve? |
|------|--------|------------|
| **[Caps Word](https://zmk.dev/docs/keymaps/behaviors/caps-word)** (`&caps_word`) | Mayúsculas para una sola palabra: se apaga sola con el espacio. | Buena para probar, sobre todo para constantes como `MAX_VALOR`. |
| **[Sticky Shift](https://zmk.dev/docs/keymaps/behaviors/sticky-key)** (`&sk LSHFT`) | Toco Shift, lo suelto, y la letra siguiente sale en mayúscula. | Buena si se me cansa el meñique. |
| **[Repetir](https://zmk.dev/docs/keymaps/behaviors/key-repeat)** (`&key_repeat`) | Repite la última tecla. | Opcional, para letras dobles. |
| **[Mouse desde el teclado](https://zmk.dev/docs/keymaps/behaviors/mouse-emulation)** (`&mkp`, `&mmv`, `&msc`) | Clics, puntero y rueda. | Opcional. Hay que activar `CONFIG_ZMK_POINTING=y` en `corne.conf` y volver a emparejar el Bluetooth. |
| **[Macros](https://zmk.dev/docs/keymaps/behaviors/macros)** | Una tecla escribe un texto o una secuencia. | Útil para algo que repita mucho. No poner contraseñas: el repo es público. |
| **[Combos](https://zmk.dev/docs/keymaps/combos)** | Dos teclas a la vez hacen otra cosa. | Los del vendedor los saqué porque podían saltar al escribir. Si vuelvo a usar, conviene `require-prior-idle-ms`, que los evita mientras escribo rápido. |
| **Capa para juegos** | Una capa simple, sin teclas de doble función. | Solo si juego con este teclado. |
| **Home row mods** | Las letras del medio (A, S, D, F…) son Ctrl, Alt, Shift y Windows al mantenerlas. | Es lo más popular, pero lleva acostumbrarse y puede activarse sin querer. Mejor cuando ya escriba cómodo. |
| **Num Word** | La capa de números se apaga sola al escribir otra cosa. | Avanzado: necesita un módulo aparte. |

Configuraciones para mirar:
- [urob/zmk-config](https://github.com/urob/zmk-config): de las más completas. Explica home row mods, combos y Num Word.
- [anthonypz/zmk-config](https://github.com/anthonypz/zmk-config): un Corne con ZMK, con combos y Caps Word.
