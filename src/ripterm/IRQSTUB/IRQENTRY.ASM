; Pass the interrupt slot to the common handler.

IRQSTUB_TEXT segment byte public 'CODE'
IRQSTUB_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
IRQSTUB_TEXT segment byte public 'CODE'
    assume   cs:IRQSTUB_TEXT, ds:DGROUP
    extrn    _IrqDispatch:near
    public   _IrqEntry
; Pass the common handler the offset for interrupt slot 0.
_IrqEntry label near
    public   _IrqEntry1
    public   _IrqEntry2
    public   _IrqEntry3
    public   _IrqEntry4
    public   _IrqEntry5
    public   _IrqEntry6
    public   _IrqEntry7
    push     ax
    mov      ax, 0
    jmp      short _IrqDispatch
; Pass the common handler the offset for interrupt slot 1.
_IrqEntry1 label near
    push     ax
    mov      ax, 2ah
    jmp      short _IrqDispatch
; Pass the common handler the offset for interrupt slot 2.
_IrqEntry2 label near
    push     ax
    mov      ax, 54h
    jmp      short _IrqDispatch
; Pass the common handler the offset for interrupt slot 3.
_IrqEntry3 label near
    push     ax
    mov      ax, 7eh
    jmp      short _IrqDispatch
; Pass the common handler the offset for interrupt slot 4.
_IrqEntry4 label near
    push     ax
    mov      ax, 0a8h
    jmp      short _IrqDispatch
; Pass the common handler the offset for interrupt slot 5.
_IrqEntry5 label near
    push     ax
    mov      ax, 0d2h
    jmp      short _IrqDispatch
; Pass the common handler the offset for interrupt slot 6.
_IrqEntry6 label near
    push     ax
    mov      ax, 0fch
    jmp      short _IrqDispatch
; Pass the common handler the offset for interrupt slot 7.
_IrqEntry7 label near
    push     ax
    mov      ax, 126h
    jmp      short _IrqDispatch
IRQSTUB_TEXT ends
    end
