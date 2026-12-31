; Separate RIP commands from terminal text.

RIPINPUT_TEXT segment byte public 'CODE'
RIPINPUT_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
    extrn    _HistoryTail:byte
    extrn    _HistoryTailSeg:byte
    extrn    _EscapeText:byte
    extrn    _RipFile:byte
    extrn    _RipBuffer:byte
    extrn    _RipBufSeg:byte
    extrn    _RipLength:byte
    extrn    _ReplyState:byte
    extrn    _CurrentChoice:byte
_DATA ends
    extrn    _LastRipChar:far
    extrn    _ClearRip:far
    extrn    _HideCaret:far
    extrn    _TermChar:far
    extrn    _AppendRip:far
    extrn    _RipCommand:far
RIPINPUT_TEXT segment byte public 'CODE'
    assume   cs:RIPINPUT_TEXT, ds:DGROUP
    public   _RipInput
; Separate RIP command input from text for the terminal.
_RipInput label far
    push     bp
    mov      bp, sp
    cmp      word ptr _RipLength, 0
    jg       check
    jmp      near ptr check6
check:
    cmp      word ptr _RipLength, 1
    jne      doHideCaret
    cmp      byte ptr [bp+6], 7ch
    je       doHideCaret
    les      bx, dword ptr _RipBuffer
    cmp      byte ptr es:[bx], 21h
    je       doClearRip
    cmp      byte ptr es:[bx], 1
    je       doClearRip
    cmp      byte ptr es:[bx], 2
    jne      doHideCaret
doClearRip:
    les      bx, dword ptr _RipBuffer
    mov      al, byte ptr es:[bx]
    cbw
    mov      word ptr _CurrentChoice, ax
    call     far ptr _ClearRip
    mov      al, byte ptr _CurrentChoice
    push     ax
    call     far ptr _TermChar
    pop      cx
    mov      al, byte ptr [bp+6]
    push     ax
    call     far ptr _TermChar
    pop      cx
    mov      word ptr _RipFile, 0
again:
    mov      ax, 1
    jmp      near ptr done
doHideCaret:
    call     far ptr _HideCaret           ; remove the caret before painting
    cmp      byte ptr [bp+6], 7ch
    jne      check3
    cmp      word ptr _RipLength, 0
    je       check2
    mov      bx, word ptr _RipLength
    mov      es, word ptr _RipBufSeg
    add      bx, word ptr _RipBuffer
    cmp      byte ptr es:[bx-1], 5ch
    jne      check2
    cmp      word ptr _RipLength, 2
    jl       doAppendRip
    mov      bx, word ptr _RipLength
    add      bx, word ptr _RipBuffer
    cmp      byte ptr es:[bx-2], 5ch
    jne      doAppendRip
    call     far ptr _RipCommand
    mov      al, byte ptr [bp+6]
    push     ax
    call     far ptr _AppendRip
    pop      cx
    or       ax, ax
    jne      again
    jmp      near ptr doClearRip3
doAppendRip:
    mov      al, byte ptr [bp+6]
    push     ax
    call     far ptr _AppendRip
    pop      cx
    or       ax, ax
    jne      again
    jmp      near ptr doClearRip3
check2:
    cmp      byte ptr _ReplyState, 5ch
    je       doAppendRip2
    call     far ptr _RipCommand
    jmp      near ptr doAppendRip4
doAppendRip2:
    mov      al, byte ptr [bp+6]
    push     ax
    call     far ptr _AppendRip
    pop      cx
    or       ax, ax
    je       dispatch
    jmp      near ptr again
dispatch:
    jmp      near ptr doClearRip3
    jmp      near ptr again
check3:
    cmp      word ptr _RipLength, 1
    jne      check4
    les      bx, dword ptr _RipBuffer
    cmp      byte ptr es:[bx], 7ch
    jne      check4
    cmp      byte ptr [bp+6], 21h
    je       doClearRip2
    cmp      byte ptr [bp+6], 1
    je       doClearRip2
    cmp      byte ptr [bp+6], 2
    jne      check4
doClearRip2:
    call     far ptr _ClearRip
check4:
    cmp      byte ptr [bp+6], 0ah
    jne      check5
    jmp      near ptr again
check5:
    cmp      byte ptr [bp+6], 0dh
    jne      doAppendRip3
    call     far ptr _LastRipChar
    cmp      ax, 5ch
    jne      doRipCommand2
    cmp      word ptr _RipLength, 2
    jl       again2
    mov      bx, word ptr _RipLength
    mov      es, word ptr _RipBufSeg
    add      bx, word ptr _RipBuffer
    cmp      byte ptr es:[bx-2], 5ch
    jne      again2
    cmp      word ptr _RipLength, 3
    jl       doRipCommand
    mov      bx, word ptr _RipLength
    add      bx, word ptr _RipBuffer
    cmp      byte ptr es:[bx-3], 5ch
    jne      doRipCommand
again2:
    dec      word ptr _RipLength
    les      bx, dword ptr _RipBuffer
    add      bx, word ptr _RipLength
    mov      byte ptr es:[bx], 0
    jmp      near ptr again
doRipCommand:
    call     far ptr _RipCommand
    jmp      short doClearRip3
    jmp      short again2
doRipCommand2:
    call     far ptr _RipCommand
    jmp      near ptr again
doAppendRip3:
    mov      al, byte ptr [bp+6]
    push     ax
    call     far ptr _AppendRip
    pop      cx
    or       ax, ax
    je       doClearRip3
    jmp      near ptr again
doClearRip3:
    call     far ptr _ClearRip
    jmp      near ptr again
    jmp      near ptr again
check6:
    cmp      byte ptr [bp+6], 21h
    je       check7
    cmp      byte ptr [bp+6], 1
    je       check7
    cmp      byte ptr [bp+6], 2
    jne      check8
check7:
    cmp      byte ptr _ReplyState, 5ch
    je       check8
    les      bx, dword ptr _EscapeText
    cmp      byte ptr es:[bx], 0
    jne      check8
    cmp      byte ptr _ReplyState, 0
    je       doAppendRip4
    cmp      byte ptr _ReplyState, 0dh
    je       doAppendRip4
    cmp      byte ptr _ReplyState, 0ah
    je       doAppendRip4
    cmp      byte ptr _ReplyState, 0bh
    je       doAppendRip4
    mov      ax, word ptr _HistoryTail
    or       ax, word ptr _HistoryTailSeg
    je       doAppendRip4
    les      bx, dword ptr _HistoryTail
    les      bx, dword ptr es:[bx+8]
    cmp      word ptr es:[bx+2], 0
    je       doAppendRip4
check8:
    cmp      byte ptr [bp+6], 1
    je       check9
    cmp      byte ptr [bp+6], 2
    jne      clearReg
check9:
    cmp      byte ptr _ReplyState, 5ch
    je       clearReg
doAppendRip4:
    mov      al, byte ptr [bp+6]
    push     ax
    call     far ptr _AppendRip
    pop      cx
    jmp      near ptr again
clearReg:
    xor      ax, ax
done:
    pop      bp
    retf
RIPINPUT_TEXT ends
    end
