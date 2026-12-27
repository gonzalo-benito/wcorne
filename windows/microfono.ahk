; microfono.ahk: mutear el micrófono en todo Windows con la tecla "Mute Mic" del Corne (Raise + E).
;
; La tecla manda Win + Alt + K (ver MUTEAR_MIC en config/corne.keymap). Este script la recibe
; y prende o apaga el micrófono predeterminado de Windows, en cualquier app.
; Necesita AutoHotkey v2: https://www.autohotkey.com

#Requires AutoHotkey v2.0
#SingleInstance Force

#!k:: {
    ; Windows tiene dos micrófonos predeterminados, que suelen ser el mismo:
    ; el general (0) y el de llamadas (2). Los dejo a los dos igual.
    try {
        apagar := !EstaMuteado(Microfono(0))
        for rol in [0, 2]
            Mutear(Microfono(rol), apagar)
        Avisar(apagar ? "Micrófono APAGADO" : "Micrófono prendido")
    } catch {
        Avisar("No pude cambiar el micrófono")
    }
}

; Cartelito al lado del mouse durante un segundo y medio.
Avisar(texto) {
    ToolTip(texto)
    SetTimer(() => ToolTip(), -1500)
}

; De acá para abajo: la parte de Windows que maneja el volumen (Core Audio).
; Devuelve el control de volumen del micrófono predeterminado para ese uso.
Microfono(rol) {
    lista := ComObject("{BCDE0395-E52F-467C-8E3D-C4579291692E}", "{A95664D2-9614-4F35-A746-DE8DB63617E6}")
    ComCall(4, lista, "int", 1, "int", rol, "ptr*", &p := 0)   ; 1 = entrada de audio
    aparato := ComValue(13, p)
    id := Buffer(16)
    DllCall("ole32\CLSIDFromString", "wstr", "{5CDF2C82-841E-4546-9722-0CF74078229A}", "ptr", id, "hresult")
    ComCall(3, aparato, "ptr", id, "uint", 23, "ptr", 0, "ptr*", &v := 0)
    return ComValue(13, v)
}

EstaMuteado(mic) {
    ComCall(15, mic, "int*", &muteado := 0)
    return muteado
}

Mutear(mic, si) => ComCall(14, mic, "int", si, "ptr", 0)
