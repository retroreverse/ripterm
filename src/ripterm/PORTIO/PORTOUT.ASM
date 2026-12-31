; Write a device register and allow time for the bus.

PORTIO_TEXT segment byte public 'CODE'
PORTIO_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
    extrn    _IoDelay:far
PORTIO_TEXT segment byte public 'CODE'
    assume   cs:PORTIO_TEXT, ds:DGROUP
    public   _PortOut
; Write a byte to the selected I/O port.
_PortOut label far
    push     bp
    mov      bp, sp
    mov      dx, word ptr [bp+6]
    mov      ax, word ptr [bp+8]
    out      dx, al
    call     far ptr _IoDelay
    xor      ah, ah
    pop      bp
    retf
PORTIO_TEXT ends
    end
