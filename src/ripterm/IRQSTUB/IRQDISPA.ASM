; Call the port handler and acknowledge the interrupt.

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
    public   _IrqDispatch
; Dispatch an interrupt to its registered handler.
_IrqDispatch label far
    push     bx
    push     cx
    push     dx
    push     si
    push     di
    push     bp
    push     es
    push     ds
    mov      dx, seg _IrqTable
    mov      ds, dx
    mov      si, offset _IrqTable
    add      si, ax
    push     word ptr [si+20h]
    push     word ptr [si+22h]
    inc      word ptr [si+26h]
    push     word ptr [si+12h]
    push     word ptr [si+10h]
    call     dword ptr [si+8]
    pop      ax
    pop      ax
    cli                                   ; hold off interrupts
    mov      al, 20h
    pop      dx
    or       dx, dx
    je       done
    out      dx, al
done:
    pop      dx
    or       dx, dx
    je       done2
    out      dx, al
done2:
    pop      ds
    pop      es
    pop      bp
    pop      di
    pop      si
    pop      dx
    pop      cx
    pop      bx
    pop      ax
    iret
IRQSTUB_TEXT ends
    end
