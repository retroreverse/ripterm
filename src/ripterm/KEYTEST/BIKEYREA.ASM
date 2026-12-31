; BIOS key status.

KEYTEST_TEXT segment byte public 'CODE'
KEYTEST_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
KEYTEST_TEXT segment byte public 'CODE'
    assume   cs:KEYTEST_TEXT, ds:DGROUP
    public   _BiosKeyReady
; Check the BIOS keyboard queue without consuming a key.
_BiosKeyReady label far
    push     bp
    mov      bp, sp
    push     si
    push     di
    mov      ax, word ptr [bp+6]
    mov      ah, al
    int      16h
    mov      ax, 0
    je       done
    mov      ax, 1
done:
    pop      di
    pop      si
    pop      bp
    retf
KEYTEST_TEXT ends
    end
