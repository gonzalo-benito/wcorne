# Mi Corne inalámbrico (ZMK)

Configuración de mi teclado **Corne** partido e inalámbrico: 42 teclas, placas nice!nano v2, pantalla nice!view y firmware [ZMK](https://zmk.dev).

![Mapa de teclas](keymap-drawer/corne.svg)

**Cómo leer el dibujo:** el pulgar **relleno de color** es el que hay que mantener para estar en esa capa: 🔵 **Lower**, el derecho; 🔴 **Raise**, el izquierdo; en Extra, los dos. Una tecla vacía no hace nada. El signo chico y gris de arriba sale con **Shift** (en Lower y Raise, también con **AltGr**; Inicio y Fin, solo con AltGr); si hay un texto chico abajo, sale al mantenerla (o al tocar dos veces, en Shift).

> GitHub vuelve a dibujar la imagen sola cada vez que cambia el keymap.

## La pantalla

![Pantalla en distintas situaciones](pantalla/pantalla.png)

Conexión, número de dispositivo Bluetooth, capa activa y la batería de **cada mitad**. Qué significa cada cosa: [GUIA.md](GUIA.md#la-pantalla).

## En pocas palabras

- **Idioma en Windows:** English (United States) – International.
- **Español:** AltGr (pulgar derecho de afuera) + N = **ñ**, y AltGr + vocal = **á é í ó ú**.
- **Capas**, cada una con un solo tema:
  - **Base:** letras.
  - **Lower** (pulgar derecho del medio): símbolos, con la mano izquierda. También flechas.
  - **Raise** (pulgar izquierdo del medio): números y flechas, con la mano derecha. También volumen y música.
  - **Extra** (Lower + Raise juntos): F1–F12, Inicio/Fin, Bluetooth y pasar a la otra computadora.
- **Signos dobles:** `( )`, `[ ]`, `{ }`, `< >`, `? ¿`, `! ¡`, `- _` y `= +` comparten tecla. El segundo sale con AltGr (en Lower, el pulgar izquierdo de afuera) o con Shift.
- **Windows:** mantener Esc = tecla Windows (Win + V, Win + Shift + S, Win + R…). Para usarla con las flechas: Raise + Z.

📖 Todo explicado en detalle, en español: **[GUIA.md](GUIA.md)**. Incluye dónde está cada símbolo, cómo editar las teclas de forma visual y cómo instalar el firmware.

## Qué hay en cada archivo

| Archivo | Para qué sirve | ¿Lo toco? |
|---------|----------------|-----------|
| [config/corne.keymap](config/corne.keymap) | **El mapa de teclas**: qué hace cada tecla en cada capa | ✅ Sí, es el principal |
| [config/corne.conf](config/corne.conf) | Ajustes: nombre Bluetooth, tiempo hasta dormirse | A veces |
| [config/corne_left.conf](config/corne_left.conf) | Ajustes de la pantalla, solo para la mitad izquierda | Casi nunca |
| [pantalla/](pantalla/) | El código de la pantalla. El diseño está en [dibujo.c](pantalla/dibujo.c) | Si quiero cambiar el diseño |
| [build.yaml](build.yaml) | Qué firmware compila GitHub (mitad izquierda, derecha y reset) | Casi nunca |
| [keymap-drawer/config.yaml](keymap-drawer/config.yaml) | Textos que aparecen en el dibujo del mapa | Si quiero cambiar el dibujo |
| `keymap-drawer/corne.svg` y `corne.yaml` | El dibujo del mapa (los genera GitHub) | ❌ No, se hacen solos |
| [.github/workflows/](.github/workflows/) | Automatizaciones de GitHub: compilar el firmware y dibujar el mapa | ❌ No |
| [windows/](windows/) | Scripts para mutear el micrófono en cualquier app y para pasar de una computadora a la otra, y [cómo instalarlos](windows/README.md) | En cada computadora |
| `config/west.yml`, `zephyr/`, `boards/` | Archivos técnicos que ZMK necesita para compilar | ❌ No |
| [GUIA.md](GUIA.md) | La guía completa | Para leer |
| [IDEAS.md](IDEAS.md) | Proyectos, teclas que se pueden agregar e ideas de la comunidad | Para anotar |

## Cambiar teclas, rápido

1. **Visual, sin compilar:** conectar la mitad izquierda por USB y abrir <https://zmk.studio> en Chrome. Para desbloquear: Lower + Raise + B.
2. **Visual, guardando en GitHub:** <https://nickcoutsos.github.io/keymap-editor/>
3. **A mano:** editar [config/corne.keymap](config/corne.keymap). Cada capa tiene arriba un dibujo en comentarios.

## Instalar el firmware

1. Subir los cambios (`git push`). GitHub compila solo.
   - La primera vez hay que activar **Actions** en el fork: ver la sección 7 de [GUIA.md](GUIA.md).
2. En la pestaña **Actions**, entrar al último "Build ZMK firmware" en verde y bajar **firmware**.
3. Conectar la mitad izquierda por USB, tocar **dos veces el botón reset** y arrastrar `corne_left.uf2` al disco `NICENANO`.
   - Si solo cambié teclas, alcanza con la izquierda.
   - Si cambié `corne.conf`, hay que instalar también `corne_right.uf2` en la derecha.

---

Basado en la configuración original del vendedor: <https://github.com/GabrielNicolasLopez/wcorne>

La pantalla está basada en [nice-view-strata](https://github.com/am/nice-view-strata), con licencia MIT.
