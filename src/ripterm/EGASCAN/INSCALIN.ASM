; Build row offsets for the 350 line display.

EGASCAN_TEXT segment byte public 'CODE'
EGASCAN_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
EGASCAN_TEXT segment byte public 'CODE'
    assume   cs:EGASCAN_TEXT, ds:DGROUP
    public   _InitScanLines
; Prepare the scan line address table.
_InitScanLines label far
    push     bp
    push     ax
    mov      ax, DGROUP
    mov      ds, ax
    pop      ax
    mov      cx, 15eh
    sub      dx, dx
    mov      si, 336ch
again:
    push     dx
    mov      ax, 50h                      ; pitch of one EGA scan line
    mul      dx
    mov      word ptr [si], ax
    add      si, 2
    pop      dx
    inc      dx
    loop     again
    pop      bp
    retf
EGASCAN_TEXT ends
    end
