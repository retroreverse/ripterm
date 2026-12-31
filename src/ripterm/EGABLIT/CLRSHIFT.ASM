; Clear shift.

EGABLIT_TEXT segment byte public 'CODE'
EGABLIT_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
EGABLIT_TEXT segment byte public 'CODE'
    assume   cs:EGABLIT_TEXT, ds:DGROUP
    public   _ClearShift
; Reset the glyph bit shift.
_ClearShift label far
    push     bp
    mov      bp, sp
    push     ds
    push     es
    push     si
    push     di
    mov      ax, 0
    mov      ds, ax
    mov      si, 417h
    mov      ax, word ptr [bp+6]
    mov      ah, byte ptr [si]
    not      al
    and      ah, al
    mov      byte ptr [si], ah
    pop      di
    pop      si
    pop      es
    pop      ds
    mov      sp, bp
    pop      bp
    retf
EGABLIT_TEXT ends
    end
