; Reduce RGB levels to EGA palette values.

EGASCAN_TEXT segment byte public 'CODE'
EGASCAN_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
EGASCAN_TEXT segment byte public 'CODE'
    assume   cs:EGASCAN_TEXT, ds:DGROUP
    public   _MapPalette
; Translate the color palette for display.
_MapPalette label far
    push     bp
    mov      bp, sp
    mov      di, word ptr [bp+6]
    mov      es, word ptr [bp+8]
    mov      si, word ptr [bp+0ah]
    mov      ds, word ptr [bp+0ch]
    mov      cx, word ptr [bp+0eh]
    sub      bx, bx
again:
    mov      byte ptr es:[di], 0
    cmp      byte ptr [bx+si], 33h
    jbe      branch
    or       byte ptr es:[di], 20h
    cmp      byte ptr [bx+si], 77h
    jbe      branch
    and      byte ptr es:[di], 0dfh
    or       byte ptr es:[di], 4
    cmp      byte ptr [bx+si], 0bbh
    jbe      branch
    or       byte ptr es:[di], 24h
branch:
    nop
    cmp      byte ptr [bx+si+1], 33h
    jbe      branch2
    or       byte ptr es:[di], 10h
    cmp      byte ptr [bx+si+1], 77h
    jbe      branch2
    and      byte ptr es:[di], 0efh
    or       byte ptr es:[di], 2
    cmp      byte ptr [bx+si+1], 0bbh
    jbe      branch2
    or       byte ptr es:[di], 12h
branch2:
    nop
    cmp      byte ptr [bx+si+2], 33h
    jbe      branch3
    or       byte ptr es:[di], 8
    cmp      byte ptr [bx+si+2], 77h
    jbe      branch3
    and      byte ptr es:[di], 0f7h
    or       byte ptr es:[di], 1
    cmp      byte ptr [bx+si+2], 0bbh
    jbe      branch3
    or       byte ptr es:[di], 9
branch3:
    nop
    add      bx, 3
    inc      di
    loop     again
    push     ax
    mov      ax, DGROUP
    mov      ds, ax
    pop      ax
    pop      bp
    retf
EGASCAN_TEXT ends
    end
