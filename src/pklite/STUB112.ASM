; PKLITE 1.12 start-up code, small model (programs under 32K), as found at the front of DIALCONV.EXE.
; TOTALP  paragraphs the unpacked program needs, PACKEDP  paragraphs of the packed load image.
; Assembled in two parts: LOADER runs where DOS loads it, UNPACK is copied to the top of memory.
        INCLUDE PARAMS.INC
CODE    SEGMENT BYTE PUBLIC 'CODE'
        ASSUME  CS:CODE,DS:NOTHING,ES:NOTHING,SS:NOTHING
UNPKW   EQU     (UNPEND-UNPACK+1)/2             ; words to copy
DATAP   EQU     2Dh                             ; PSP + this stub, in paragraphs
STACKP  EQU     20h                             ; paragraphs for the temporary stack

        ORG     100h
LOADER: mov     ax,TOTALP
        mov     dx,PACKEDP
        add     ax,0
        cmp     ax,ds:[2]                       ; top of memory in the PSP
        jae     NOMEM
        sub     ax,STACKP
        cli
        mov     ss,ax
        sti
        sub     ax,19h
        mov     es,ax
        push    ax
        mov     cx,UNPKW
        xor     di,di
        push    di
        mov     si,OFFSET UNPACK
        cld
        rep     movsw
        retf                                    ; to UNPACK in its new place
NOMEM:  mov     ah,9
        mov     dx,OFFSET MSG
        int     21h
        int     20h
MSG     DB      'Not enough memory$'  ; Loader memory failure message

; ---- move the packed data up under this code, last byte first
UNPACK: std
        mov     bx,ds
        push    bx
        add     bx,DATAP
        add     bx,dx
        mov     bp,cs
        mov     ax,dx
        and     ah,0Fh
        mov     cl,4
        mov     si,dx
        shl     si,cl
        mov     cx,si
        shr     cx,1
        dec     si
        dec     si
        mov     di,si
        sub     bp,ax
        sub     bx,ax
        mov     es,bp
        mov     ds,bx
        rep     movsw
        cld
        mov     ds,bp
        pop     es
        push    es
        mov     di,100h
        xor     si,si
        lodsw
        xchg    bp,ax                           ; BP = flag bits, DX = number left
        mov     dx,16
        jmp     NEXT
; ---- the flag word ran out: fetch another one and go on
FILL1:  lodsw
        xchg    bp,ax
        mov     dl,16
        jmp     SHORT LEN1
FILL2:  lodsw
        xchg    bp,ax
        mov     dl,16
        jmp     SHORT LEN2
FILL3:  lodsw
        xchg    bp,ax
        mov     dl,16
        jmp     SHORT LEN3
FILL4:  lodsw
        xchg    bp,ax
        mov     dl,16
        jmp     SHORT OFF1
FILL5:  lodsw
        xchg    bp,ax
        mov     dl,16
        jmp     SHORT OFF2
FILL6:  lodsw
        xchg    bp,ax
        mov     dl,16
        jmp     SHORT OFF3
FILL0:  lodsw
        xchg    bp,ax
        mov     dl,16
        jc      MATCH
; ---- main loop
LITER:  movsb
NEXT:   shr     bp,1
        dec     dx
        jz      FILL0
        jnc     LITER
; ---- match length
MATCH:  xor     cx,cx
        xor     bx,bx
        shr     bp,1
        dec     dx
        jz      FILL1
LEN1:   rcl     bx,1
        shr     bp,1
        dec     dx
        jz      FILL2
LEN2:   rcl     bx,1
        test    bx,bx
        jz      GOTLEN
        shr     bp,1
        dec     dx
        jz      FILL3
LEN3:   rcl     bx,1
        cmp     bl,6
        jb      GOTLEN
        shr     bp,1
        dec     dx
        jnz     LEN4
        lodsw
        xchg    bp,ax
        mov     dl,16
LEN4:   rcl     bx,1
GOTLEN: mov     cl,cs:[bx+(LENTAB-UNPACK)]
        cmp     cl,10
        je      LONG
; ---- match offset, high part
OFFSETS:xor     bx,bx
        cmp     cx,2
        je      LOWBYT
        shr     bp,1
        dec     dx
        jz      FILL4
OFF1:   jc      LOWBYT
        shr     bp,1
        dec     dx
        jz      FILL5
OFF2:   rcl     bx,1
        shr     bp,1
        dec     dx
        jz      FILL6
OFF3:   rcl     bx,1
        shr     bp,1
        dec     dx
        jnz     OFF4
        lodsw
        xchg    bp,ax
        mov     dl,16
OFF4:   rcl     bx,1
        cmp     bl,2
        jae     OFFLONG
HIGHTAB:mov     bh,cs:[bx+(OFFTAB-UNPACK)]
LOWBYT: lodsb
        mov     bl,al
        push    si
        mov     si,di
        sub     si,bx
        cli
        rep     movs BYTE PTR es:[di],BYTE PTR es:[si]
        sti
        pop     si
        jmp     NEXT
OFFLONG:shr     bp,1
        dec     dx
        jnz     OFF5
        lodsw
        xchg    bp,ax
        mov     dl,16
OFF5:   rcl     bx,1
        cmp     bl,8
        jb      HIGHTAB
        shr     bp,1
        dec     dx
        jnz     OFF6
        lodsw
        xchg    bp,ax
        mov     dl,16
OFF6:   rcl     bx,1
        cmp     bl,17h
        jb      HIGHTAB
        shr     bp,1
        dec     dx
        jnz     OFF7
        lodsw
        xchg    bp,ax
        mov     dl,16
OFF7:   rcl     bx,1
        and     bx,0DFh
        xchg    bl,bh
        jmp     LOWBYT
; ---- long match, or the end
LONG:   lodsb
        add     cl,al
        adc     ch,0
        cmp     al,0FFh
        jne     OFFSETS
; ---- relocate the program: groups of count, segment, offsets
        pop     bx
        mov     bp,bx
        add     bx,10h
RELSEG: xor     ax,ax
        lodsb
        xchg    cx,ax
        jcxz    START
        lodsw
        add     ax,bx
        mov     es,ax
RELOC:  lodsw
        xchg    di,ax
        add     es:[di],bx
        loop    RELOC
        jmp     RELSEG
; ---- start it
START:  lodsw
        add     ax,bx
        cli
        mov     ss,ax
        lodsw
        mov     sp,ax
        sti
        lodsw
        add     bx,ax
        push    bx
        lodsw
        push    ax
        mov     es,bp
        mov     ds,bp
        xor     ax,ax
        mov     bx,ax
        mov     cx,ax
        mov     dx,ax
        mov     bp,ax
        mov     si,ax
        mov     di,ax
        retf
LENTAB  DB      3,0,2,10,4,5,0,0,0,0,0,0,6,7,8,9  ; Match length decoding table
OFFTAB  DB      1,2,0,0,3,4,5,6,0,0,0,0,0,0,0,0,7,8,9,10,11,12,13  ; Back reference offset decoding table
UNPEND  LABEL   BYTE  ; Unpend
        ORG     100h+1D0h-1                     ; the packed data starts on a paragraph
        DB      0
CODE    ENDS
        END     LOADER
