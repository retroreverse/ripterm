; Interrupt driven receive queue.

UARTIRQ_TEXT segment byte public 'CODE'
UARTIRQ_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
UARTIRQ_TEXT segment byte public 'CODE'
    assume   cs:UARTIRQ_TEXT, ds:DGROUP
    public   _ReceiveIrq
; Service incoming serial data at interrupt time.
_ReceiveIrq label far
    push     bp
    mov      bp, sp
    push     ds
    push     si
    sti
    lds      si, dword ptr [bp+6]
again:
    mov      dx, word ptr [si+0ah]
    mov      cx, word ptr [si+0ch]
    sub      cx, word ptr [si+0eh]
    jge      again2
    add      cx, 1000h
again2:
    add      dx, 5
    in       al, dx
    jmp      short adjust
adjust:
    sub      dx, 5
    or       byte ptr [si+12h], al
    and      al, 1
    je       check
    in       al, dx
    cmp      cx, 0fffh
    jge      again2
    mov      bx, word ptr [si+0ch]
    mov      byte ptr [bx+si+20h], al
    inc      word ptr [si+0ch]
    and      word ptr [si+0ch], 0fffh
    inc      cx
    jmp      short again2
check:
    cmp      cx, 0c00h
    jle      loadPtr
    add      dx, 4
    in       al, dx
    jmp      short load
load:
    mov      bx, word ptr [si+14h]
    not      bx
    and      al, bl
    out      dx, al
loadPtr:
    lds      si, dword ptr [si]
    mov      ax, ds
    or       ax, si
    jne      again
    pop      si
    pop      ds
    pop      bp
    retf
UARTIRQ_TEXT ends
    end
