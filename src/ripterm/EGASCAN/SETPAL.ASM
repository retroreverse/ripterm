; Set palette.

EGASCAN_TEXT segment byte public 'CODE'
EGASCAN_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
EGASCAN_TEXT segment byte public 'CODE'
    assume   cs:EGASCAN_TEXT, ds:DGROUP
    public   _SetPalette
; Set palette.
_SetPalette label far
    push     bp
    mov      bp, sp
    mov      si, word ptr [bp+6]
    mov      ds, word ptr [bp+8]
    mov      cx, word ptr [bp+0ah]
    sub      bx, bx
    cmp      cx, 10h
    jle      again
    mov      cx, 10h
again:
    mov      bh, byte ptr [si]
    mov      ax, 1000h
    int      10h                          ; call the video BIOS
    inc      bl
    inc      si
    loop     again
    push     ax
    mov      ax, DGROUP
    mov      ds, ax
    pop      ax
    pop      bp
    retf
EGASCAN_TEXT ends
    end
