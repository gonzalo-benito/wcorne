# Guía para configurar mi Corne (ZMK)

Guía para aprender a cambiar las teclas de este teclado, sobre todo de forma **visual**, sin escribir código.

Mi repositorio: <https://github.com/gonzalo-benito/wcorne>

![Mapa de teclas](keymap-drawer/corne.svg)

El pulgar relleno de color es el que hay que mantener: 🔵 Lower (derecho), 🔴 Raise (izquierdo), los dos para Extra.

## 1. Qué es este teclado

- **Corne**: teclado partido en dos mitades, con 42 teclas (21 por lado).
- **Placas nice!nano v2**: el "cerebro" de cada mitad. Bluetooth y USB-C.
- **Pantalla nice!view** (mitad izquierda): muestra la conexión, la capa activa y la batería de los dos lados. Ver [La pantalla](#la-pantalla).
- **Firmware ZMK**: el programa que corre en el teclado y decide qué hace cada tecla.
- **Mitad izquierda = central**: es la que se conecta a la computadora y la que guarda el mapa de teclas. La derecha solo le avisa qué teclas se apretaron.

Como hay pocas teclas, se usan **capas**: mantenés una tecla de pulgar y el resto cambia de función (como Shift, pero para símbolos, números, etc.).

## 2. Idioma en Windows: English International

En Windows, el idioma del teclado tiene que ser **English (United States) – International**, el mismo que uso en las notebooks. En Windows 11: Configuración → Hora e idioma → Idioma y región → Inglés → Opciones de idioma → Teclados.

El teclado no manda letras: manda "posiciones de tecla", y Windows las traduce según el idioma configurado. Si pongo Windows en Español (Latinoamérica), los símbolos se desordenan.

Cómo escribir en español:

| Quiero      | Con AltGr                      | Otra forma                              |
|-------------|--------------------------------|-----------------------------------------|
| ñ / Ñ       | AltGr + N / AltGr + Shift + N  | `~` y después la n                      |
| á é í ó ú   | AltGr + vocal                  | `'` y después la vocal                  |
| ü           | AltGr + Y                      | `"` y después la u                      |
| ¿           | AltGr + `/`                    | Lower + AltGr + X (o Lower + Shift + X) |
| ¡           | Lower + AltGr + C              | Lower + Shift + C                       |

**AltGr es el pulgar derecho de afuera** (donde antes estaba Insert). En Lower, como ese pulgar está ocupado, uso el **izquierdo de afuera**, que ahí también es AltGr.

**Teclas muertas:** `'`, `"`, `` ` ``, `~` y `^` esperan la tecla siguiente para combinarse. Para que salgan solas (una comilla, por ejemplo), apretalas y después **espacio**.

## 3. Mapa de teclas

Cada capa tiene un solo tema:

| Capa | Cómo se activa | Qué tiene |
|------|----------------|-----------|
| **Base** | siempre | letras |
| **Lower** | mantener el pulgar **derecho** del medio | **símbolos**, con la mano izquierda; flechas |
| **Raise** | mantener el pulgar **izquierdo** del medio | **números** y flechas, con la mano derecha; volumen y música |
| **Extra** | mantener los **dos** | F1–F12, Inicio/Fin, Bluetooth |

La regla para acordarse: **un pulgar mantiene la capa y la otra mano escribe**.

### ¿Dónde está cada cosa? (índice rápido)

"Lower + Q" quiere decir: mantener Lower y apretar la tecla donde está la Q. Ahí, **AltGr es el pulgar izquierdo de afuera**.

| Quiero | Cómo sale |
|--------|-----------|
| `ñ` `á é í ó ú` | AltGr + N / AltGr + vocal |
| `(` `)` | Lower + S / Lower + AltGr + S |
| `[` `]` | Lower + D / Lower + AltGr + D |
| `{` `}` | Lower + F / Lower + AltGr + F |
| `<` `>` | Lower + G / Lower + AltGr + G (también Shift + `,` y Shift + `.`) |
| `?` `¿` | Lower + X / Lower + AltGr + X |
| `!` `¡` | Lower + C / Lower + AltGr + C |
| `@` | Lower + Q |
| `#` | Lower + W |
| `$` | Lower + E |
| `%` | Lower + R (también Raise + T) |
| `&` | Lower + T |
| `=` | Lower + B (también Raise + G) |
| `_` | Lower + AltGr + V |
| `-` | Lower + V (también Raise + P) |
| `+` | Lower + AltGr + B (también Raise + O) |
| `*` | Raise + `'` (también Lower + H) |
| `^` | Lower + Y |
| `\|` | Lower + U |
| `\` | Lower + I |
| `~` | Lower + O |
| `` ` `` | Lower + P |
| `/` | tecla `/` de la base (también Raise + AltGr + `'`) |
| `;` `:` | tecla al lado de la L / con Shift |
| `'` `"` | tecla a la derecha del `;` / con Shift |
| Números | Raise, lado derecho, como una calculadora. El 0 está en la L |
| Flechas | Raise o Lower + `;` (↑), `.` (←), `/` (↓), Esc (→) |
| Windows + flechas | Raise + Z + la flecha |
| Inicio / Fin | Raise + AltGr + ← / → (también Extra + ← / →) |
| RePág / AvPág | Extra + ↑ / Extra + ↓ |
| Supr | Raise + Bksp |
| F1–F12 | Extra, toda la fila de arriba (F1 en Tab, F12 en Bksp) |
| Volumen | Raise + Tab (mutear), Q (bajar), W (subir) |
| Mutear micrófono | Raise + E |
| Música | Raise + A (anterior), S (play/pausa), D (siguiente) |
| Bluetooth | Extra + A (anterior), S (siguiente), G (borrar) |
| Pasar a la otra computadora (teclado, mouse y monitor) | Extra + D (personal), Extra + F (trabajo) |

En los dibujos, `·` = la tecla no hace nada.

### Base

```
Tab   Q  W  E  R  T  |  Y  U  I  O  P  Bksp
Shft* A  S  D  F  G  |  H  J  K  L  ;  '
Ctrl  Z  X  C  V  B  |  N  M  ,  .  /  Esc·Win
      Alt Raise Spc  |  Enter Lower AltGr
```
- `Shft*`: un toque es Shift, dos toques rápidos es Bloq Mayús.
- `Esc·Win`: si la **toco** es Esc; si la **mantengo** es la tecla **Windows**.

### Lower: símbolos y flechas

Los más usados están del lado izquierdo, porque el pulgar derecho está manteniendo la capa. Donde hay dos signos, el segundo sale agregando **AltGr** (el pulgar izquierdo de afuera). Con **Shift** también sale.

Por ejemplo, con Lower mantenido: S abre `(`, y AltGr + S cierra `)`.

Las flechas están en el mismo lugar que en Raise.

```
Tab   @  #    $    %    &    |  ^  |  \  ~  `  Bksp
Shft  ·  ( )  [ ]  { }  < >  |  *  ·  ·  ·  ↑  ·
Ctrl  ·  ? ¿  ! ¡  - _  = +  |  ·  ·  ·  ←  ↓  →
```

### Raise: números, flechas y volumen

```
Mute  Vol-  Vol+  Mic  ·  %  |  7  8  9  +  -  Supr
Shft  Ant   Play  Sig  ·  =  |  4  5  6  0  ↑  * /
Ctrl  Win   ·     ·    ·  ·  |  1  2  3  ←  ↓  →
```
- `* /`: sola es `*`; con **AltGr** (el pulgar derecho de afuera) es `/`. Con Shift también sale.
- **AltGr + ←** es Inicio y **AltGr + →** es Fin. Sumando Shift, seleccionan hasta el principio o el final de la línea.
- `Mute` apaga el sonido y `Mic` apaga el micrófono.
- `Mic` manda **Win + Alt + K**, el atajo de Windows 11 para el micrófono. Sin nada más, solo funciona en llamadas de apps compatibles, como Teams. Para que funcione en **cualquier app**, hay que instalar un script en cada computadora: los pasos están en [windows/README.md](windows/README.md).

### Extra: Lower + Raise juntos

```
F1    F2   F3   F4  F5  F6        |  F7  F8  F9  F10     F11    F12
Shft  BT←  BT→  PC1 PC2 BTborrar  |  ·   ·   ·   ·       RePág  ·
Ctrl  Alt  ·    ·   ·   Studio    |  ·   ·   ·   Inicio  AvPág  Fin
```
- **F1 a F12** ocupan toda la fila de arriba, de una mitad a la otra.
- **Inicio / Fin / RePág / AvPág** están en las mismas teclas que las flechas, como con Fn en una notebook.
- **Bluetooth:** `BT←` y `BT→` cambian entre los dispositivos guardados (hasta 5) y `BTborrar` borra el emparejamiento del actual. Están acá para no tocarlos sin querer, y el de borrar está separado de los otros dos.
- **PC1 y PC2** pasan el teclado, el mouse y el monitor a esa computadora (1 = personal, 2 = trabajo). Necesitan un script abierto en las dos: ver [windows/README.md](windows/README.md). Sin el script, cambia solo el teclado.
- **Shift, Ctrl y Alt** están para combinar: Shift + Fin selecciona hasta el final de la línea, y Alt + F4 cierra la ventana.
- `Studio` desbloquea el teclado para editarlo en ZMK Studio (ver sección 4).

### La pantalla

![Pantalla en distintas situaciones](pantalla/pantalla.png)

De arriba hacia abajo:

1. **Conexión:** USB, o Bluetooth con el **número de dispositivo** (1 a 5, se cambia con `BT←` y `BT→`, en Extra). A la derecha, la cadena: unida = conectado, cortada = la computadora no responde, a medio armar = esperando que lo empareje.
2. **Las cuatro placas:** las capas. La rellena es la activa: Base abajo, después Lower, Raise y Extra (la de arriba, a rayas cuando no está activa).
3. **Las dos baterías:** la mitad izquierda y la mitad derecha del teclado. Cada celda es un 20%. El rayo aparece si la izquierda está enchufada. Si la derecha se ve vacía del todo, no está conectada.

Se vuelve a dibujar solo cuando cambia algo, para no gastar batería.

El código está en la carpeta [pantalla/](pantalla/). El diseño está en [dibujo.c](pantalla/dibujo.c) y los íconos, dibujados con `#`, en [iconos.h](pantalla/iconos.h). Por ejemplo, para tener fondo claro se intercambian `FONDO` y `TINTA`, al principio de `dibujo.c`.

### Atajos de Windows

Mantener **Esc** (abajo a la derecha) es la tecla **Windows**. Funciona directo, sin cambiar de capa: mantengo Esc y aprieto la otra tecla.

| Atajo | Qué hace |
|-------|----------|
| Win + V | historial del portapapeles |
| Win + Shift + S | captura de una parte de la pantalla |
| Win + G | Xbox Game Bar (juegos, grabar pantalla) |
| Win + R | Ejecutar (comandos) |
| Win + E | explorador de archivos |
| Win + D | mostrar el escritorio |
| Win + S | buscar |
| Win + L | bloquear la PC |
| Win + Tab | ver todas las ventanas |
| Win + . | emojis |

Para abrir el **menú Inicio** (Win sola): mantener Esc un momento y soltarla sin apretar otra tecla.

Ctrl + C / V / X / Z y Alt + Tab funcionan directo en la base.

**Windows con las flechas** (mover ventanas): mantener **Raise + Z**, que ahí es Windows, y tocar la flecha. No se puede con la de Esc, porque en Raise esa tecla es la flecha →.

| Atajo | Qué hace |
|-------|----------|
| Win + flechas | acomodar la ventana: a un lado, al otro, maximizar, minimizar |
| Win + Shift + ← / → | pasar la ventana al otro monitor |
| Win + Ctrl + ← / → | cambiar de escritorio virtual |

### Qué cambió respecto del teclado del vendedor

- Está pensado para Windows en English International, no en español.
- Insert pasó a ser AltGr.
- Los números están solo en Raise y los símbolos en Lower. Antes los números estaban repetidos en las dos capas.
- El Bluetooth pasó a Extra.
- Saqué los **combos** (E + R = `<`, R + T = `>`, Y + U = `+`, H + J = `-`, N + M = `*`): esos signos ya están en Lower, y como "er" o "rt" son letras que se escriben seguidas, podían saltar sin querer.
- Saqué la segunda capa base (la que se activaba con Espacio + Enter): era igual, pero sin Bloq Mayús.

## 4. Configurar de forma visual

Hay dos herramientas visuales. Conviene elegir **una** y quedarse con ella, para no tener dos versiones distintas del mapa.

### Opción A: ZMK Studio (cambios al instante, sin compilar)

Es una página web que habla directo con el teclado por USB.

1. Conectá la **mitad izquierda** por cable USB.
2. Abrí <https://zmk.studio> en **Chrome o Edge** (Firefox no sirve). También hay una aplicación de escritorio en la misma página.
3. Elegí conectar por USB y seleccioná el teclado.
4. Desbloquealo: mantené **Lower + Raise** y apretá la **B** (que ahí es `Studio`).
5. Vas a ver el teclado dibujado. Elegí la capa arriba, hacé clic en una tecla y elegí su nueva función.
6. Tocá **Save** para que quede guardado en el teclado.

Lo que tenés que saber:
- Sirve para cambiar qué hace cada tecla en cada capa. **No** sirve para crear combos ni comportamientos nuevos (tap-dance, etc.); eso se hace en el archivo (opción B o sección 5).
- Lo que guardás en Studio **tapa** lo que diga el archivo `corne.keymap`. Si después instalás un firmware nuevo y no ves tus cambios del archivo, usá **"Restore Stock Settings"** en Studio para volver a lo que dice el archivo.
- Documentación: <https://zmk.dev/docs/features/studio>

### Opción B: Keymap Editor (visual, guarda en GitHub)

Página web que lee tu repositorio de GitHub, te muestra el teclado dibujado y, al guardar, hace el commit por vos. Después GitHub compila el firmware.

1. Necesitás tu propio repositorio en GitHub (ver sección 6).
2. Abrí <https://nickcoutsos.github.io/keymap-editor/>
3. Conectá tu cuenta de GitHub y elegí el repositorio `wcorne`.
4. Editá las teclas con clics. También permite editar combos y comportamientos.
5. Guardá (commit). GitHub compila solo y bajás el firmware (sección 7).

Código y ayuda: <https://github.com/nickcoutsos/keymap-editor>

### Extra: el dibujo del mapa

La imagen del principio de esta guía ([keymap-drawer/corne.svg](keymap-drawer/corne.svg)) la hace **keymap-drawer** a partir de `corne.keymap`. **GitHub la vuelve a dibujar sola** cada vez que cambio el keymap (workflow "Dibujar keymap" en la pestaña Actions) y la sube en un commit nuevo. Por eso, después de subir un cambio, conviene hacer `git pull` antes de seguir editando en la computadora.

Los textos que aparecen en cada tecla (por ejemplo "Supr" en vez de "DEL") se eligen en [keymap-drawer/config.yaml](keymap-drawer/config.yaml).

Sirve también para imprimirla y tener un "machete" al lado del teclado mientras me acostumbro.

- Web: <https://caksoylar.github.io/keymap-drawer>
- Código: <https://github.com/caksoylar/keymap-drawer>

## 5. Editar el archivo a mano (control total)

Todo está en [config/corne.keymap](config/corne.keymap). Cada capa es una grilla de 12 + 12 + 12 + 6 teclas, en el mismo orden que el dibujo de arriba.

| Escribo            | Hace                                                   |
|--------------------|--------------------------------------------------------|
| `&kp A`            | manda la tecla A                                       |
| `&kp LC(C)`        | manda Ctrl + C                                         |
| `&kp RA(N)`        | manda AltGr + N (= ñ en English International)         |
| `&mo LOWER`        | activa la capa LOWER mientras la mantengo              |
| `&trans`           | usa lo que haya en la capa de abajo                    |
| `&none`            | no hace nada                                           |
| `&bt BT_NXT`       | siguiente dispositivo Bluetooth                        |
| `&mt LGUI ESC`     | tocar = Esc, mantener = Windows                        |
| `&kp ABRE_PREG`    | `¿` (nombre propio, definido arriba en el archivo)     |
| `&parentesis`      | `(`, y con AltGr o Shift `)` (definido en "behaviors")         |

Arriba de cada capa, en el archivo, hay un dibujo en comentarios (`//`) con lo que hace cada tecla. **Si cambio una tecla, conviene cambiar también ese dibujo**, así el archivo se sigue entendiendo.

Ejemplo: para que la tecla de Tab (arriba a la izquierda) sea Esc, en la capa `base` cambiás `&kp TAB` por `&kp ESC`.

Nombres de todas las teclas: <https://zmk.dev/docs/keymaps/list-of-keycodes>

Más documentación:
- Capas: <https://zmk.dev/docs/keymaps/behaviors/layers>
- Combos: <https://zmk.dev/docs/keymaps/combos>
- Tap-dance (varios toques): <https://zmk.dev/docs/keymaps/behaviors/tap-dance>
- Mod-morph (otro signo con AltGr o Shift): <https://zmk.dev/docs/keymaps/behaviors/mod-morph>
- Hold-tap (tocar vs. mantener): <https://zmk.dev/docs/keymaps/behaviors/hold-tap>
- Capas condicionales (Lower + Raise = Extra): <https://zmk.dev/docs/keymaps/conditional-layers>
- Bluetooth: <https://zmk.dev/docs/keymaps/behaviors/bluetooth>
- Opciones de `corne.conf` (sueño, batería, etc.): <https://zmk.dev/docs/config>

## 6. Mi repositorio

- **Mío:** <https://github.com/gonzalo-benito/wcorne> (en git se llama `origin`). Acá subo mis cambios.
- **Del vendedor:** <https://github.com/GabrielNicolasLopez/wcorne> (en git se llama `vendedor`). Lo uso solo para ver si él cambió algo: `git fetch vendedor`.

Qué hay en cada carpeta: ver el [README](README.md#qué-hay-en-cada-archivo).

Comandos básicos, desde la carpeta del repo:
```bash
git pull                 # traer lo último de GitHub (por ejemplo, el dibujo nuevo)
git add -A               # preparar todos mis cambios
git commit -m "qué cambié"
git push                 # subir a GitHub (compila el firmware solo)
```

## 7. Compilar, instalar y probar

**Compilar** es convertir `corne.keymap` en los archivos `.uf2` que entiende el teclado. Lo hace GitHub, así que no hace falta instalar ningún programa.

### La primera vez: activar GitHub Actions

En los forks viene apagado. Entrar a <https://github.com/gonzalo-benito/wcorne/actions> y tocar **"I understand my workflows, go ahead and enable them"**. Después, elegir **"Build ZMK firmware"** a la izquierda y tocar **"Run workflow"**.

### Compilar e instalar

1. Cada vez que subo un cambio, GitHub lo compila solo (pestaña **Actions**, tarda unos minutos).
2. Entro a la última ejecución de "Build ZMK firmware" en verde y bajo el archivo **firmware** (.zip).
3. Adentro hay tres archivos:
   - `corne_left.uf2` → mitad izquierda
   - `corne_right.uf2` → mitad derecha
   - `settings_reset.uf2` → borra todo (solo para problemas)
4. Una mitad por vez, y **un solo archivo en cada una** (si arrastro los dos juntos, queda cargado el equivocado y no anda nada). Conecto la mitad por USB y **toco dos veces rápido el botón reset**. Aparece un disco llamado `NICENANO`.
5. Arrastro el `.uf2` que corresponde. El disco desaparece solo: ya está instalado. Si Windows muestra el error `0x800701B1`, tocar **Cancel**: es porque el teclado se reinicia apenas recibe el archivo.

Si solo cambié teclas o el dibujo de la pantalla, alcanza con actualizar la **izquierda**. Si cambié `corne.conf`, actualizo las dos.

### Antes de instalar: riesgos

Instalar un firmware equivocado **no arruina el teclado**: con dos toques al botón reset siempre se puede volver a entrar e instalar otro.

- **Guardar una copia del firmware anterior:** cuando aparece el disco `NICENANO`, si adentro hay un archivo `CURRENT.UF2`, copiarlo a la computadora antes de arrastrar el nuevo. Es lo que tiene cargado esa mitad en ese momento.
- **No confundir las mitades:** `corne_left` va en la izquierda y `corne_right` en la derecha.
- **No usar `settings_reset` si todo anda:** borra los emparejamientos.
- **Tener otro teclado a mano** la primera vez, por las dudas.

### Probar que quedó bien

- **Ver qué tiene cargado el teclado:** <https://zmk.studio>, con la mitad izquierda por USB. Muestra las capas dibujadas.
- **Ver qué tecla llega a la computadora:** <https://config.qmk.fm/#/test>. Se ilumina cada tecla que aprieto (sirve para cualquier teclado). Para los símbolos es más fácil abrir el Bloc de notas y escribir.

Prueba rápida en el Bloc de notas: `¿Qué hacés, ñandú? ¡(100 + 20) * 3 = [360]!`

### Si algo sale mal

- **La pantalla se apagó y no responde al instante:** es normal. Después de 20 minutos sin uso, el teclado se apaga para ahorrar batería. Cualquier tecla lo despierta; tarda unos segundos en reconectar y esa primera tecla puede perderse. Cada mitad se despierta con sus propias teclas. El tiempo se cambia en [config/corne.conf](config/corne.conf).
- **No veo mis cambios:** puede haber algo guardado desde ZMK Studio, que tapa al archivo. En Studio, usar **"Restore Stock Settings"**.
- **Las mitades dejan de conectarse entre sí:** instalar `settings_reset` en las dos, después `corne_left` y `corne_right` en cada una, y resetear las dos a la vez. Después hay que volver a emparejar el Bluetooth con la computadora.
- **Dice conectado por Bluetooth pero no escribe** (o toqué `BTborrar` sin querer): quitar "Corne" de los dispositivos Bluetooth de Windows, apretar `BTborrar` (Extra + G), apagar y prender el Bluetooth de Windows y volver a emparejar.
- **La pantalla quedó apagada:** el teclado del vendedor tenía una tecla para apagarla, y ese estado queda guardado aunque cambie el firmware. Para prenderla, agregar por un rato una tecla `&ext_power EP_ON` (ver [IDEAS.md](IDEAS.md#teclado-y-bluetooth)).
- **Aparece Windows cuando quería Esc:** toqué Esc y otra tecla demasiado seguidas, o lo mantuve más de 0,2 segundos. Hay que soltar Esc antes de apretar la siguiente.
- **Quedó todo en mayúsculas:** dos toques rápidos a Shift activan Bloq Mayús. Se apaga igual, con otros dos toques.
- **Los símbolos o la ñ salen cambiados:** revisar que Windows esté en English International (sección 2).
- **Quiero volver al firmware del vendedor:** instalar la copia de `CURRENT.UF2`, si la guardé. Si no, su configuración está en <https://github.com/GabrielNicolasLopez/wcorne>.

Guía oficial: <https://zmk.dev/docs/user-setup> y problemas comunes: <https://zmk.dev/docs/troubleshooting>

## 8. Para practicar

- Aprender a escribir con el nuevo teclado: <https://www.keybr.com> y <https://monkeytype.com>
- Comunidad ZMK (Discord, en inglés): <https://zmk.dev/community/discord/invite>
- Placa nice!nano: <https://nicekeyboards.com/docs/nice-nano/>

Consejo: los primeros días vas a escribir lento. Es normal. Imprimí el dibujo del principio de esta guía, practicá 10–15 minutos por día en keybr, y cambiá de a poco solo lo que te moleste.
