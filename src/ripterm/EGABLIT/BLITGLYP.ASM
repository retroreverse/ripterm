; Blit glyph.

EGABLIT_TEXT segment byte public 'CODE'
EGABLIT_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
EGABLIT_TEXT segment byte public 'CODE'
    assume   cs:EGABLIT_TEXT, ds:DGROUP
    public   _BlitGlyph
; Transfer the glyph bitmap to the display.
_BlitGlyph label far
    push     bp
    mov      bp, sp
    push     ds
    push     es
    push     si
    push     di
    mov      ax, word ptr [bp+6]
    mov      ds, ax
    mov      si, word ptr [bp+8]
    mov      ax, word ptr [bp+0ah]
    mov      es, ax
    mov      di, word ptr [bp+0ch]
    xor      ch, ch
    mov      dx, 3ceh                     ; EGA graphics controller
    mov      al, 8
    out      dx, al
    inc      dx
    mov      al, 7fh
    out      dx, al
    dec      dx
    mov      al, 3
    out      dx, al
    inc      dx
    mov      al, 1
    out      dx, al
    mov      dx, 3c4h
    mov      al, 2
    out      dx, al
    inc      dx
    mov      al, 8
    out      dx, al
    mov      cl, byte ptr [bp+0eh]
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
again:
    mov      bl, byte ptr es:[di]
    mov      ah, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cx
    jg       again
    dec      dx
    mov      al, 2
    out      dx, al
    inc      dx
    mov      al, 4
    out      dx, al
    mov      cl, byte ptr [bp+0eh]
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    inc      di
again2:
    mov      bl, byte ptr es:[di]
    mov      ah, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cx
    jg       again2
    dec      dx
    mov      al, 2
    out      dx, al
    inc      dx
    mov      al, 2
    out      dx, al
    mov      cl, byte ptr [bp+0eh]
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    inc      di
    inc      di
again3:
    mov      bl, byte ptr es:[di]
    mov      ah, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cx
    jg       again3
    dec      dx
    mov      al, 2
    out      dx, al
    inc      dx
    mov      al, 1
    out      dx, al
    mov      cl, byte ptr [bp+0eh]
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    inc      di
    inc      di
    inc      di
again4:
    mov      bl, byte ptr es:[di]
    mov      ah, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cx
    jg       again4
    mov      dx, 3ceh                     ; EGA graphics controller
    mov      al, 8
    out      dx, al
    inc      dx
    mov      al, 0ffh
    out      dx, al
    mov      dx, 3c4h
    mov      al, 2
    out      dx, al
    inc      dx
    mov      al, 0fh
    out      dx, al
    pop      di
    pop      si
    pop      es
    pop      ds
    mov      sp, bp
    pop      bp
    retf
EGABLIT_TEXT ends
    end
