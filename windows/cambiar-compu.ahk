; cambiar-compu.ahk: pasar de una computadora a la otra con una sola tecla del Corne.
;
; En la capa Extra, "Compu 1" manda Ctrl + Alt + F13 y "Compu 2" manda Ctrl + Alt + F14
; (ver ir_a_compu_1 en config/corne.keymap). Este script recibe el atajo y manda el monitor
; y el mouse a la otra computadora. El teclado se cambia solo, un instante después.
;
; Tiene que estar abierto en las DOS computadoras. Pasos en README.md.
; Necesita AutoHotkey v2 y ControlMyMonitor (https://www.nirsoft.net/utils/control_my_monitor.html).

#Requires AutoHotkey v2.0
#SingleInstance Force

; Entrada del monitor donde está enchufada cada computadora
; (el último número de "ControlMyMonitor.exe /SetValue Primary 60 ...").
ENTRADA := Map(1, 15,   ; compu 1: personal
               2, 17)   ; compu 2: trabajo
; El canal del mouse (botón de abajo) es el mismo número que la compu: 1 o 2.

; Lo propio de cada computadora se pregunta la primera vez y queda guardado acá.
AJUSTES := A_AppData "\cambiar-compu.ini"

ESPERA := 2000   ; milisegundos que espero a que el mouse conteste

if A_Args.Length && A_Args[1] = "/estado" {   ; solo consulta el mouse, no cambia nada
    FileAppend(EstadoMouse(), A_Args[2], "UTF-8")
    ExitApp
}

ESTA_COMPU := QueCompuEs()
PROGRAMA_MONITOR := BuscarControlMyMonitor()

; Clic derecho en la "H" verde: para probar el mouse sin cambiar nada.
A_TrayMenu.Add("Ver si encuentra el mouse", (*) => MsgBox("Compu " ESTA_COMPU "`nMouse: " EstadoMouse(), "Cambiar compu"))

^!F13:: IrA(1)
^!F14:: IrA(2)

IrA(compu) {
    if compu = ESTA_COMPU
        return   ; ya estoy acá
    try Run('"' PROGRAMA_MONITOR '" /SetValue Primary 60 ' ENTRADA[compu])
    catch
        TrayTip("No pude cambiar el monitor.", "Cambiar compu")
    if !CambiarMouse(compu)
        TrayTip("No encontré el mouse. Usá el botón de abajo.", "Cambiar compu")
}

QueCompuEs() {
    n := IniRead(AJUSTES, "general", "compu", "")
    while !(n = "1" || n = "2") {
        r := InputBox("¿Qué computadora es esta?`n`n1 = personal`n2 = trabajo", "Cambiar compu", "w260 h170")
        if r.Result != "OK"
            ExitApp
        n := Trim(r.Value)
        IniWrite(n, AJUSTES, "general", "compu")
    }
    return Integer(n)
}

BuscarControlMyMonitor() {
    guardado := IniRead(AJUSTES, "general", "controlmymonitor", "")
    for ruta in [guardado,
                 A_ProgramFiles "\NirSoft\ControlMyMonitor\ControlMyMonitor.exe",
                 A_ProgramFiles "\ControlMyMonitor\ControlMyMonitor.exe"]
        if ruta != "" && FileExist(ruta)
            return ruta
    ruta := FileSelect(1, , "¿Dónde está ControlMyMonitor.exe?", "Programa (*.exe)")
    if ruta = ""
        ExitApp
    IniWrite(ruta, AJUSTES, "general", "controlmymonitor")
    return ruta
}

; ---------------------------------------------------------------------------
; Mouse Logitech: le mando la misma orden que su botón de abajo (protocolo HID++,
; función 0x1814 "Change Host"). Solo le hace caso a la compu donde está conectado.
; ---------------------------------------------------------------------------

CambiarMouse(canal) {
    encontrado := false
    RecorrerMouse((con, indice, funcion, actual, total) => (
        encontrado := true,
        ; No contesta: para cuando contestaría, ya se fue.
        Escribir(con, [0x11, indice, funcion, 0x1A, canal - 1])))
    return encontrado
}

EstadoMouse() {
    texto := ""
    RecorrerMouse((con, indice, funcion, actual, total) =>
        texto .= "canal " (actual + 1) " de " total " (indice " Format("0x{:X}", indice) ", funcion " funcion ")`n")
    return texto = "" ? "no encontrado`n" : texto
}

; Busca el mouse (el primer aparato Logitech que sepa cambiar de computadora) y llama a hacer().
RecorrerMouse(hacer) {
    for ruta in RutasLogitech() {
        con := Abrir(ruta)
        if !con
            continue
        if r := BuscarEnCanal(con) {
            indice := r[2], funcion := r[5]
            if h := Preguntar(con, indice, funcion, 0x0A, []) {
                hacer(con, indice, funcion, h[6], h[5])
                Cerrar(con)
                return
            }
        }
        Cerrar(con)
    }
}

; Les pregunta a todos los lugares a la vez y se queda con el primero que sepa cambiar de compu.
; Quieto unos segundos, el mouse se duerme y tarda hasta 1 segundo en contestar: por eso ESPERA.
BuscarEnCanal(con) {
    ; 0xFF = conectado por Bluetooth; 1 a 6 = lugares del receptor USB.
    for indice in [0xFF, 1, 2, 3, 4, 5, 6]
        Escribir(con, [0x11, indice, 0, 0x0A, 0x18, 0x14])
    limite := A_TickCount + ESPERA
    while (resta := limite - A_TickCount) > 0 {
        r := Leer(con, resta)
        if r && r[3] = 0 && r[4] = 0x0A && r[5]
            return r
    }
    return false
}

; Manda una pregunta y espera la respuesta que le corresponde (o nada, si no contesta).
Preguntar(con, indice, funcion, pedido, datos) {
    if !Escribir(con, [0x11, indice, funcion, pedido, datos*])
        return false
    limite := A_TickCount + ESPERA
    while (resta := limite - A_TickCount) > 0 {
        r := Leer(con, resta)
        if !r
            return false
        if r[2] = indice && r[3] = funcion && r[4] = pedido
            return r
        if r[2] = indice && r[3] = 0xFF && r[4] = funcion   ; contestó con un error
            return false
    }
    return false
}

; ---------------------------------------------------------------------------
; De acá para abajo: cómo se habla con un aparato USB o Bluetooth en Windows.
; ---------------------------------------------------------------------------

; Rutas de los canales de Logitech que aceptan mensajes HID++ largos (20 bytes).
RutasLogitech() {
    static hid := DllCall("LoadLibrary", "str", "hid.dll", "ptr"), setup := DllCall("LoadLibrary", "str", "setupapi.dll", "ptr")
    rutas := []
    guid := Buffer(16)
    DllCall("hid\HidD_GetHidGuid", "ptr", guid)
    lista := DllCall("setupapi\SetupDiGetClassDevsW", "ptr", guid, "ptr", 0, "ptr", 0, "uint", 0x12, "ptr")
    dato := Buffer(A_PtrSize = 8 ? 32 : 28, 0)
    NumPut("uint", dato.Size, dato)
    while DllCall("setupapi\SetupDiEnumDeviceInterfaces", "ptr", lista, "ptr", 0, "ptr", guid, "uint", A_Index - 1, "ptr", dato) {
        detalle := Buffer(2048, 0)
        NumPut("uint", A_PtrSize = 8 ? 8 : 6, detalle)
        if !DllCall("setupapi\SetupDiGetDeviceInterfaceDetailW", "ptr", lista, "ptr", dato, "ptr", detalle, "uint", detalle.Size, "ptr", 0, "ptr", 0)
            continue
        ruta := StrGet(detalle.Ptr + 4, "UTF-16")
        if EsCanalLogitech(ruta)
            rutas.Push(ruta)
    }
    DllCall("setupapi\SetupDiDestroyDeviceInfoList", "ptr", lista)
    return rutas
}

EsCanalLogitech(ruta) {
    h := DllCall("CreateFileW", "str", ruta, "uint", 0, "uint", 3, "ptr", 0, "uint", 3, "uint", 0, "ptr", 0, "ptr")
    if h = -1
        return false
    sirve := false
    atributos := Buffer(12, 0), NumPut("uint", 12, atributos)
    if DllCall("hid\HidD_GetAttributes", "ptr", h, "ptr", atributos) && NumGet(atributos, 4, "ushort") = 0x046D
        && DllCall("hid\HidD_GetPreparsedData", "ptr", h, "ptr*", &pp := 0) {
        caps := Buffer(64, 0)
        DllCall("hid\HidP_GetCaps", "ptr", pp, "ptr", caps)
        DllCall("hid\HidD_FreePreparsedData", "ptr", pp)
        ; Página propia del fabricante, y mensajes de 20 bytes de ida y de vuelta.
        sirve := NumGet(caps, 2, "ushort") >= 0xFF00 && NumGet(caps, 4, "ushort") = 20 && NumGet(caps, 6, "ushort") = 20
    }
    DllCall("CloseHandle", "ptr", h)
    return sirve
}

Abrir(ruta) {
    h := DllCall("CreateFileW", "str", ruta, "uint", 0xC0000000, "uint", 3, "ptr", 0, "uint", 3, "uint", 0x40000000, "ptr", 0, "ptr")
    if h = -1
        return false
    return {h: h, evento: DllCall("CreateEventW", "ptr", 0, "int", true, "int", false, "ptr", 0, "ptr")}
}

Cerrar(con) {
    DllCall("CloseHandle", "ptr", con.h)
    DllCall("CloseHandle", "ptr", con.evento)
}

Escribir(con, bytes) {
    b := Buffer(20, 0)
    for v in bytes
        NumPut("uchar", v, b, A_Index - 1)
    return Transferir("WriteFile", con, b, 500)
}

Leer(con, espera) {
    b := Buffer(20, 0)
    if !Transferir("ReadFile", con, b, espera)
        return false
    r := []
    loop 20
        r.Push(NumGet(b, A_Index - 1, "uchar"))
    return r
}

; Lee o escribe, y si no pasa nada en "espera" milisegundos, cancela.
Transferir(que, con, b, espera) {
    o := Buffer(A_PtrSize = 8 ? 32 : 20, 0)
    NumPut("ptr", con.evento, o, A_PtrSize = 8 ? 24 : 16)
    if !DllCall(que, "ptr", con.h, "ptr", b, "uint", b.Size, "ptr", 0, "ptr", o) {
        if A_LastError != 997   ; 997 = en curso
            return false
        if DllCall("WaitForSingleObject", "ptr", con.evento, "uint", espera) != 0
            DllCall("CancelIoEx", "ptr", con.h, "ptr", o)
    }
    return DllCall("GetOverlappedResult", "ptr", con.h, "ptr", o, "uint*", &n := 0, "int", true) && n > 0
}
