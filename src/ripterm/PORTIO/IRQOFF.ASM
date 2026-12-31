; Mask hardware interrupts.

PORTIO_TEXT segment byte public 'CODE'
PORTIO_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
PORTIO_TEXT segment byte public 'CODE'
    assume   cs:PORTIO_TEXT, ds:DGROUP
    public   _IrqOff
; Disable interrupts.
_IrqOff label far
    cli
    xor      ax, ax
    retf
PORTIO_TEXT ends
    end
