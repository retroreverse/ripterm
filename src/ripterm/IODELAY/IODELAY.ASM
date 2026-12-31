; Port access delay.

IODELAY_TEXT segment byte public 'CODE'
IODELAY_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
IODELAY_TEXT segment byte public 'CODE'
    assume   cs:IODELAY_TEXT, ds:DGROUP
    public   _IoDelay
; Allow time for the hardware between port accesses.
_IoDelay label far
    retf
IODELAY_TEXT ends
    end
