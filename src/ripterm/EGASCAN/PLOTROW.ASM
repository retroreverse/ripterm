; Plot row.

EGASCAN_TEXT segment byte public 'CODE'
EGASCAN_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
EGASCAN_TEXT segment byte public 'CODE'
    assume   cs:EGASCAN_TEXT, ds:DGROUP
    public   _PlotRow
; Write a row of pixels.
_PlotRow label far
    push     bp
    mov      bp, sp
    mov      si, word ptr [bp+6]
    mov      ds, word ptr [bp+8]
    mov      dx, word ptr [bp+0ch]
    cmp      dx, 15eh
    jge      setup
    push     dx
    push     si
    push     ds
    push     ax
    mov      ax, DGROUP
    mov      ds, ax
    pop      ax
    mov      si, 336ch
    shl      dx, 1
    add      si, dx
    mov      di, word ptr [si]
    pop      ds
    pop      si
    pop      dx
    mov      ax, 0a000h
    mov      es, ax
    mov      bx, word ptr [bp+0ah]
    mov      cx, bx
    mov      al, 2
    mov      dx, 3c4h                     ; EGA sequencer
    out      dx, al
    inc      dx
    mov      al, 1
    out      dx, al
    cld
    push     di
    repne movsb
    pop      di
    mov      cx, bx
    mov      al, 2
    mov      dx, 3c4h
    out      dx, al
    inc      dx
    mov      al, 2
    out      dx, al
    push     di
    repne movsb
    pop      di
    mov      cx, bx
    mov      al, 2
    mov      dx, 3c4h
    out      dx, al
    inc      dx
    mov      al, 4
    out      dx, al
    push     di
    repne movsb
    pop      di
    mov      cx, bx
    mov      al, 2
    mov      dx, 3c4h
    out      dx, al
    inc      dx
    mov      al, 8
    out      dx, al
    push     di
    repne movsb
    pop      di
    mov      al, 2
    mov      dx, 3c4h
    out      dx, al
    inc      dx
    mov      al, 0fh
    out      dx, al
setup:
    push     ax
    mov      ax, DGROUP
    mov      ds, ax
    pop      ax
    pop      bp
    retf
EGASCAN_TEXT ends
    end
