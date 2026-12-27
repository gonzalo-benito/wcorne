# Scripts para Windows

1. [Mutear el micrófono en cualquier app](#mutear-el-micrófono-en-cualquier-app) (Raise + E)
2. [Pasar a la otra computadora](#pasar-a-la-otra-computadora) (Extra + D / Extra + F)

# Mutear el micrófono en cualquier app

Con esto, la tecla de micrófono del Corne (**Raise + E**) prende y apaga el micrófono de Windows, en cualquier app. Hay que hacerlo una vez en cada computadora. En el teclado no hay que cambiar nada.

**Cómo funciona:** la tecla manda Win + Alt + K. El script [microfono.ahk](microfono.ahk) queda abierto esperando esa combinación y, cuando llega, prende o apaga el micrófono.

## Instalarlo

1. **Instalar AutoHotkey v2** desde <https://www.autohotkey.com>. Si la computadora es del trabajo, ver antes si se puede.
2. **Copiar el script** a `Documentos\AutoHotkey`. Si la computadora usa mi misma cuenta de OneDrive, puede que ya esté ahí. Si no, abrir [microfono.ahk](microfono.ahk) en GitHub y tocar el botón de descargar (la flecha hacia abajo, arriba a la derecha del código).
3. **Abrirlo** con doble clic. Aparece una "H" verde al lado del reloj, a veces escondida detrás de la flechita `^`.
4. **Probarlo** con Raise + E, o con Win + Alt + K desde el teclado de la computadora. Al lado del mouse tiene que aparecer "Micrófono APAGADO", y al tocar de nuevo, "Micrófono prendido".
5. **Hacer que se abra solo** al entrar a Windows:
   1. Apretar Win + R, escribir `shell:startup` y dar Enter. Se abre la carpeta Inicio.
   2. Arrastrar `microfono.ahk` a esa carpeta **manteniendo Alt**, que crea un acceso directo en vez de mover el archivo.

## Si algo no anda

- **No aparece el cartelito:** ver que la "H" verde esté al lado del reloj. Si no está, abrir el script de nuevo.
- **Anda con Win + Alt + K pero no con Raise + E:** el problema está en el teclado, no en el script.
- **Dice "No pude cambiar el micrófono":** ver que Windows tenga un micrófono de entrada elegido, en Configuración > Sistema > Sonido.
- **Teams (u otra app) lo muestra prendido:** es normal. Se apaga en Windows, y la app no siempre se entera.

## Sacarlo

- **Por ahora:** clic derecho en la "H" verde y Exit.
- **Para siempre:** además, Win + R, `shell:startup`, y borrar el acceso directo.

# Pasar a la otra computadora

Una tecla del Corne pasa **teclado, mouse y monitor** a la otra computadora:

| Tecla | Va a | Corne | Mouse | Entrada del monitor |
|---|---|---|---|---|
| Extra + D (`PC 1`) | personal | 1 | canal 1 | 15 |
| Extra + F (`PC 2`) | trabajo | 2 | canal 2 | 17 |

**Cómo funciona:** el Corne le manda un atajo a la computadora actual. Ahí, [cambiar-compu.ahk](cambiar-compu.ahk) cambia el monitor (con ControlMyMonitor) y el mouse (le manda la misma orden que su botón de abajo). Un instante después, el teclado se pasa solo.

## Instalarlo (en las dos computadoras)

1. Tener instalados **AutoHotkey v2** y [ControlMyMonitor](https://www.nirsoft.net/utils/control_my_monitor.html).
2. Copiar [cambiar-compu.ahk](cambiar-compu.ahk) a `Documentos\AutoHotkey` (se baja de GitHub igual que el del micrófono) y abrirlo con doble clic.
3. La primera vez pregunta **qué computadora es**: 1 = personal, 2 = trabajo. Si no encuentra ControlMyMonitor, también pregunta dónde está.
4. Con el mouse conectado a esa computadora, clic derecho en la "H" verde y **"Ver si encuentra el mouse"**. Tiene que decir el canal: 1 en la personal, 2 en la del trabajo.
5. Hacer que se abra solo, igual que el del micrófono: Win + R, `shell:startup`, y arrastrarlo ahí manteniendo Alt.
6. Probar la ida y la vuelta con las dos computadoras despiertas: Extra + F y Extra + D.

Cada computadora manda el monitor y el mouse hacia la otra. Si el script está en una sola, desde la que no lo tiene vuelve únicamente el teclado: el mouse se trae con su botón de abajo y el monitor con el acceso directo.

Es normal que el mouse llegue hasta un segundo después que el monitor: quieto se duerme, y tarda en contestar.

## Si algo no anda

- **La otra computadora tiene que estar prendida y despierta.** Si no, el mouse queda sin conexión: usar su botón de abajo.
- **El mouse no cambia:** probar "Ver si encuentra el mouse" en la computadora donde está conectado. Si dice "no encontrado", moverlo y probar de nuevo.
- **El teclado no cambia:** ver que no esté enchufado por USB.
- **El monitor no cambia:** probar el acceso directo de siempre. Los números de entrada están arriba de todo en el script.
- **Contestó mal qué computadora es:** Win + R, `%APPDATA%`, borrar `cambiar-compu.ini` y abrir el script de nuevo.
