; Read a port and clear the high half of AX.

PORTIO_TEXT segment byte public 'CODE'
PORTIO_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
    extrn    _IoDelay:far
PORTIO_TEXT segment byte public 'CODE'
    assume   cs:PORTIO_TEXT, ds:DGROUP
    public   _PortIn
; Read a byte from the selected I/O port.
_PortIn label far
    push     bp
    mov      bp, sp
    mov      dx, word ptr [bp+6]
    in       al, dx
    mov      dx, word ptr [bp+6]
    call     far ptr _IoDelay
    xor      ah, ah
    pop      bp
    retf
PORTIO_TEXT ends
    end
