; Move planes.

EGABLIT_TEXT segment byte public 'CODE'
EGABLIT_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
EGABLIT_TEXT segment byte public 'CODE'
    assume   cs:EGABLIT_TEXT, ds:DGROUP
    public   _MovePlanes
; Move planar video data.
_MovePlanes label far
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
    mov      dx, word ptr [bp+10h]
    mov      bx, word ptr [bp+12h]
    sub      bx, word ptr [bp+0eh]
    mov      ah, byte ptr [bp+0eh]
    xor      ch, ch
again:
    mov      cl, ah
    rep movsb                             ; copy the block
    add      si, bx
    add      di, bx
    dec      dx
    jg       again
    pop      di
    pop      si
    pop      es
    pop      ds
    mov      sp, bp
    pop      bp
    retf
EGABLIT_TEXT ends
    end
