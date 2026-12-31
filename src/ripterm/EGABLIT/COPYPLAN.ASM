; Copy planes.

EGABLIT_TEXT segment byte public 'CODE'
EGABLIT_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
EGABLIT_TEXT segment byte public 'CODE'
    assume   cs:EGABLIT_TEXT, ds:DGROUP
    public   _CopyPlanes
; Copy the selected video bit planes.
_CopyPlanes label far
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
    mov      cx, word ptr [bp+0eh]
    rep movsb                             ; copy the block
    pop      di
    pop      si
    pop      es
    pop      ds
    mov      sp, bp
    pop      bp
    retf
EGABLIT_TEXT ends
    end
