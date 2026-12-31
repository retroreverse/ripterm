; Xor glyph.

EGABLIT_TEXT segment byte public 'CODE'
EGABLIT_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
EGABLIT_TEXT segment byte public 'CODE'
    assume   cs:EGABLIT_TEXT, ds:DGROUP
    public   _XorGlyph
; Combine glyph pixels with the destination using XOR.
_XorGlyph label far
    push     bp
    mov      bp, sp
    push     ds
    push     es
    push     si
    push     di
    mov      ax, word ptr [bp+6]
    mov      ds, ax
    mov      ax, word ptr [bp+0ah]
    mov      es, ax
    mov      ch, 2
    mov      dx, 3ceh                     ; EGA graphics controller
    mov      al, 3
    out      dx, al
    inc      dx
    mov      al, byte ptr [bp+10h]
    out      dx, al
    dec      dx
    mov      al, 8
    out      dx, al
    inc      dx
    mov      al, byte ptr [bp+12h]
    out      dx, al
    mov      dx, 3c4h
    mov      al, ch
    out      dx, al
    inc      dx
    mov      al, 8
    out      dx, al
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    mov      cl, byte ptr [bp+0eh]
again:
    mov      bl, byte ptr es:[di]
    mov      al, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cl
    jg       again
    dec      dx
    mov      al, ch
    out      dx, al
    inc      dx
    mov      al, 4
    out      dx, al
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    mov      cl, byte ptr [bp+0eh]
    inc      di
again2:
    mov      bl, byte ptr es:[di]
    mov      al, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cl
    jg       again2
    dec      dx
    mov      al, ch
    out      dx, al
    inc      dx
    mov      al, 2
    out      dx, al
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    mov      cl, byte ptr [bp+0eh]
    inc      di
    inc      di
again3:
    mov      bl, byte ptr es:[di]
    mov      al, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cl
    jg       again3
    dec      dx
    mov      al, ch
    out      dx, al
    inc      dx
    mov      al, 1
    out      dx, al
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    mov      cl, byte ptr [bp+0eh]
    inc      di
    inc      di
    inc      di
again4:
    mov      bl, byte ptr es:[di]
    mov      al, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cl
    jg       again4
    mov      dx, 3ceh                     ; EGA graphics controller
    mov      al, 8
    out      dx, al
    inc      dx
    mov      al, byte ptr [bp+14h]
    out      dx, al
    mov      dx, 3c4h
    mov      al, ch
    out      dx, al
    inc      dx
    mov      al, 8
    out      dx, al
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    mov      cl, byte ptr [bp+0eh]
    inc      si
again5:
    mov      bl, byte ptr es:[di]
    mov      al, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cl
    jg       again5
    dec      dx
    mov      al, ch
    out      dx, al
    inc      dx
    mov      al, 4
    out      dx, al
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    mov      cl, byte ptr [bp+0eh]
    inc      di
    inc      si
again6:
    mov      bl, byte ptr es:[di]
    mov      al, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cl
    jg       again6
    dec      dx
    mov      al, ch
    out      dx, al
    inc      dx
    mov      al, 2
    out      dx, al
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    mov      cl, byte ptr [bp+0eh]
    inc      di
    inc      di
    inc      si
again7:
    mov      bl, byte ptr es:[di]
    mov      al, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cl
    jg       again7
    dec      dx
    mov      al, ch
    out      dx, al
    inc      dx
    mov      al, 1
    out      dx, al
    mov      si, word ptr [bp+8]
    mov      di, word ptr [bp+0ch]
    mov      cl, byte ptr [bp+0eh]
    inc      di
    inc      di
    inc      di
    inc      si
again8:
    mov      bl, byte ptr es:[di]
    mov      al, byte ptr [si]
    mov      byte ptr [si], bl
    add      di, 4
    add      si, 50h
    dec      cl
    jg       again8
    mov      dx, 3ceh                     ; EGA graphics controller
    mov      al, 8
    out      dx, al
    inc      dx
    mov      al, 0ffh
    out      dx, al
    mov      dx, 3ceh
    mov      al, 3
    out      dx, al
    inc      dx
    mov      al, 0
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
