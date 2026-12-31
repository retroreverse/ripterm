; Restore the interrupted program registers.

IRQSTUB_TEXT segment byte public 'CODE'
IRQSTUB_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
_CONST segment word public 'CONST'
    extrn    _IrqTable:byte
_CONST ends
IRQSTUB_TEXT segment byte public 'CODE'
    assume   cs:IRQSTUB_TEXT, ds:DGROUP
    public   _IrqReturn
; Restore the saved interrupt context and return.
_IrqReturn label far
    pop      ds
    pop      es
    pop      bp
    pop      di
    pop      si
    pop      dx
    pop      cx
    pop      bx
    push     ax
    push     bp
    mov      bp, sp
    push     ds
    push     si
    push     ax
    mov      ax, seg _IrqTable
    mov      ds, ax
    mov      si, offset _IrqTable
    add      si, word ptr [bp-6]
    mov      ax, word ptr [si]
    mov      word ptr [bp+2], ax
    mov      ax, word ptr [si+2]
    xchg     word ptr [bp+4], ax
    pop      si
    pop      si
    pop      ds
    pop      bp
    retf
IRQSTUB_TEXT ends
    end
