; Save the resident image and run the child.

SWAP_TEXT segment byte public 'CODE'
SWAP_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
    extrn    _SwapHandle:byte
    extrn    _SwapPath:byte
    extrn    _SwapBuffer:byte
    extrn    _SwapState:byte
    extrn    _SwapMode:byte
    extrn    _SwapInfo:byte
    extrn    _SwapSize:byte
    extrn    _SwapType:byte
    extrn    _SwapMethod:byte
    extrn    _SwapOrder:byte
    extrn    _SwapCount:byte
    extrn    _SwapLimit:byte
    extrn    _SwapTable:byte
    extrn    _SwapResult:byte
    extrn    _SwapStatus:byte
    extrn    _SwapCalls:byte
_DATA ends
SWAP_TEXT segment byte public 'CODE'
    assume   cs:SWAP_TEXT, ds:DGROUP
    public   _SwapStub
; Transfer control to the resident swapper.
_SwapStub label near
    public   _SwapExec
    call     near ptr getDosVector
    call     near ptr splitArena
    call     near ptr runChild
    call     near ptr restoreDosVector
    jmp      short moveStub
    nop
splitArena:
    mov      ax, word ptr ds:stubSegment
    sub      ax, word ptr ds:firstMcb
    mov      bx, offset residentEnd
    mov      cl, 4
    shr      bx, cl
    inc      bx
    add      ax, bx
    mov      bx, word ptr ds:firstMcb
    mov      es, bx
    mov      byte ptr es:[0], 4dh
    mov      word ptr es:[3], ax
    mov      bx, es
    add      ax, bx
    inc      ax
    mov      es, ax
    mov      byte ptr es:[0], 5ah
    mov      word ptr es:[1], 0
    mov      bx, word ptr ds:arenaEnd
    sub      bx, ax
    dec      bx
    mov      word ptr es:[3], bx
    ret
moveStub:
    mov      si, offset execArgs
    mov      di, si
    mov      cx, 5f0h
    sub      cx, si
    mov      ax, cs
    mov      ds, ax
    mov      ax, word ptr ds:stackSegment
    mov      bx, offset stubEnd
    mov      ss, ax
    mov      sp, bx
    mov      es, ax
    add      si, cx
    dec      si
    add      di, cx
    dec      di
    std                                   ; copy backwards to allow overlap
    rep movsb
    cld
    mov      ax, es
    mov      ds, ax
    mov      word ptr cs:enterStub+3, ax
    mov      bx, offset setBlockRange
    mov      word ptr cs:enterStub+1, bx
    jmp      short enterStub
    nop
enterStub:
    db       0eah, 0, 0, 0, 0   ; far jump to relocated code
firstMcb label word  ; First DOS memory control block
    db       2 dup (0)
stubSegment label word  ; Stub segment
    db       2 dup (0)
arenaEnd label word  ; Arena end
    db       2 dup (0)
stackSegment label word  ; Stack segment
    db       6 dup (0)
stubFlags label word  ; Stub flags
    db       249, 0
execBlock label word  ; Exec block
    db      0, 0, 255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0
    db      0, 0, 0, 0, 0, 0, 0, 0
    db       24 dup (0)
    db       24 dup (0)
    db       18 dup (0)
commandTail label word  ; DOS command line passed to the child
    db      0, '/C ', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    db      0, 0
    db       24 dup (0)
    db       24 dup (0)
    db       24 dup (0)
    db       24 dup (0)
    db       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13
savedSS label word  ; Stack segment before the swap
    db       2 dup (0)
savedSP label word  ; Stack pointer before the swap
    db       2 dup (0)
runChild:
    push     bp
    push     ds
    mov      ax, ds
    mov      word ptr ds:execBlock, ax
    mov      dx, 0a9h
    mov      bx, 9bh
    mov      ax, ds
    mov      es, ax
    mov      word ptr cs:savedSS, ss
    mov      word ptr cs:savedSP, sp
    mov      al, 0
    mov      ah, 4bh
    int      21h                          ; execute the child
    jb       childDone
    mov      ax, 0
childDone:
    mov      word ptr cs:execResult, ax
    mov      ss, word ptr cs:savedSS
    mov      sp, word ptr cs:savedSP
    pop      ds
    pop      bp
    ret
oldDos label word  ; Saved DOS vector offset
    db       2 dup (0)
oldDosSeg label word  ; Saved DOS vector segment
    db       2 dup (0)
trapExit:
    pushf
    sti                                   ; let pending interrupts through
    cmp      ah, 4ch
    jne      chainDos
    inc      byte ptr cs:execState
    and      byte ptr cs:execState, 1
    je       saveExitCode
    mov      byte ptr cs:returnMode, al
    jmp      short chainDos
    nop
saveExitCode:
    mov      byte ptr cs:exitCode, al
chainDos:
    popf
    jmp      dword ptr cs:oldDos
getDosVector:
    mov      ax, 3521h
    int      21h
    mov      word ptr ds:oldDos, bx
    mov      word ptr ds:oldDosSeg, es
    mov      dx, offset trapExit
    mov      ax, 2521h
    int      21h
    ret
restoreDosVector:
    push     ds
    mov      dx, word ptr ds:oldDos
    mov      ax, word ptr ds:oldDosSeg
    mov      ds, ax
    mov      ax, 2521h
    int      21h
    pop      ds
    ret
execArgs label word  ; Exec arguments
    db       2 dup (0)
argOffset label word  ; Argument offset
    db       2 dup (0)
argSegment label word  ; Argument segment
    db       2 dup (0)
rangeStart label word  ; Range start
    db       4 dup (0)
rangeEnd label word  ; Range end
    db       4 dup (0)
srcBlock label word  ; Source memory block
    db       4 dup (0)
destBlock label word  ; Destination memory block
    db       4 dup (0)
swapMask label word  ; Swap mask
    db       'ESAAAAAA.$$$', 0
swapFile label word  ; Swap file
    db      0, ':\', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    db      0, 0
    db       24 dup (0)
    db       24 dup (0)
    db       9 dup (0)
diskBuf label word  ; Buffer for disk transfers
    db       6 dup (0)
storeHandle label word  ; Store handle
    db       2 dup (0)
pageOffset label word  ; Page offset
    db       2 dup (0)
chunkLeft label word  ; Bytes left in the current chunk
    db       2 dup (0)
storePos label word  ; Store position
    db       2 dup (0)
storePosHi label word  ; Store position hi
    db       2 dup (0)
pageFrame label word  ; EMS page frame
    db       2 dup (0)
xmsDriver label word  ; XMS driver
    db       2 dup (0)
xmsSegment label word  ; XMS segment
    db       2 dup (0)
storeType label word  ; Store type
    db       1 dup (0)
returnMode label word  ; Return mode
    db       1 dup (0)
exitCode label word  ; Child process exit status
    db       1 dup (0)
execState label word  ; Exec state
    db       1 dup (0)
execResult label word  ; Exec result
    db       2 dup (0)
xmsMove label word  ; XMS block move descriptor
    db       16 dup (0)
moveEms:
    push     ds
    push     es
    push     dx
    mov      ax, ds
    mov      es, ax
    mov      word ptr cs:pageOffset, dx
    mov      word ptr cs:chunkLeft, cx
nextChunk:
    lds      ax, dword ptr cs:storePos
    mov      dx, ds
    mov      cx, 4000h
    div      cx
    push     dx
    mov      dx, bx
    mov      bx, ax
    mov      ax, 4400h
    int      67h
    cmp      ah, 0
    inc      bx
    mov      ax, 4401h
    int      67h
    inc      bx
    mov      ax, 4402h
    int      67h
    inc      bx
    mov      ax, 4403h
    int      67h
    pop      si
    mov      cx, 0ffffh
    sub      cx, si
    mov      ax, word ptr cs:chunkLeft
    cmp      ax, cx
    ja       setup
    mov      cx, ax
setup:
    push     cx
    mov      di, word ptr cs:pageOffset
    mov      ax, word ptr cs:pageFrame
    mov      ds, ax
    rep movsb                             ; copy the block
    pop      cx
    add      word ptr cs:pageOffset, cx
    sub      word ptr cs:chunkLeft, cx
    push     dx
    lds      ax, dword ptr cs:storePos
    mov      dx, ds
    add      ax, cx
    adc      dx, 0
    mov      word ptr cs:storePos, ax
    mov      word ptr cs:storePosHi, dx
    pop      bx
    cmp      word ptr cs:chunkLeft, 0
    je       done
    jmp      short nextChunk
done:
    pop      dx
    pop      es
    pop      ds
    ret
moveXms:
    push     bx
    push     dx
    push     di
    push     si
    push     ds
    push     es
    mov      di, ds
    mov      ax, cs
    mov      ds, ax
    mov      ax, di
    mov      si, offset xmsMove
    mov      word ptr cs:[si], cx
    mov      word ptr cs:[si+2], 0
    mov      word ptr cs:[si+0ch], dx
    mov      word ptr cs:[si+0eh], ax
    mov      word ptr cs:[si+0ah], 0
    mov      word ptr cs:[si+4], bx
    mov      ax, word ptr cs:storePos
    mov      word ptr cs:[si+6], ax
    mov      ax, word ptr cs:storePosHi
    mov      word ptr cs:[si+8], ax
    mov      ah, 0bh
    call     dword ptr cs:xmsDriver
    les      ax, dword ptr cs:storePos
    mov      dx, es
    add      ax, cx
    adc      dx, 0                        ; carry into the high word
    mov      word ptr cs:storePos, ax
    mov      word ptr cs:storePosHi, dx
    pop      es
    pop      ds
    pop      si
    pop      di
    pop      dx
    pop      bx
    ret
moveMemory:
    push     ax
    push     dx
    mov      ax, es
    xor      dx, dx
    shl      ax, 1
    rcl      dx, 1
    shl      ax, 1
    rcl      dx, 1
    shl      ax, 1
    rcl      dx, 1
    shl      ax, 1
    rcl      dx, 1
    add      ax, si
    adc      dx, 0
    mov      word ptr [di], ax
    mov      word ptr [di+2], dx
    pop      dx
again:
    pop      ax
again2:
    ret
copyBlock:
    push     si
    push     di
again3:
    mov      al, byte ptr cs:storeType
    cmp      al, 0
    jne      check
    call     near ptr moveEms
    jmp      short again4
    nop
check:
    cmp      al, 1
    jne      load
    call     near ptr moveXms
    jmp      short again4
    nop
load:
    mov      ah, 3fh
    int      21h
again4:
    pop      di
again5:
    pop      si
    ret
skipRange:
    sub      cx, dx
    mov      bx, es
    mov      ax, ds
    sbb      ax, bx
    add      cx, 1
    adc      ax, 0
    mov      bx, word ptr cs:storeHandle
    cmp      byte ptr cs:storeType, 2
    je       load2
    add      word ptr cs:storePos, cx
    adc      word ptr cs:storePosHi, ax
    ret
load2:
    mov      dx, cx
    mov      cx, ax
    mov      ax, 4201h
    int      21h
    ret
chunkSize:
    cmp      ax, 0
    jne      setup2
    cmp      cx, 0fc00h
    jb       branch
setup2:
    push     ax
    push     cx
    mov      cx, 0fc00h
    nop
    call     near ptr copyBlock
    mov      ax, ds
    add      ax, 0fc0h
    nop
    mov      ds, ax
    pop      cx
    pop      ax
    sub      cx, 0fc00h
    sbb      ax, 0                        ; carry into the high word
    jmp      short chunkSize
branch:
    call     near ptr copyBlock
    ret
transferRange:
    sub      cx, dx
    mov      bx, es
    mov      ax, ds
    sbb      ax, bx
    add      cx, 1
    adc      ax, 0
    push     dx
    mov      bx, es
    shr      bx, 1
    rcr      dx, 1
    shr      bx, 1
    rcr      dx, 1
again6:
    shr      bx, 1
again7:
    rcr      dx, 1
    shr      bx, 1
    rcr      dx, 1
    mov      ds, dx
    pop      dx
    and      dx, 0fh                      ; keep the low nibble
    mov      bx, word ptr cs:storeHandle
again8:
    call     near ptr chunkSize
    ret
readBlockInfo:
    mov      dx, offset diskBuf
again9:
    mov      cx, 6
    mov      bx, word ptr ds:storeHandle
    call     near ptr copyBlock
    ret
loadBlock:
    mov      ax, word ptr [bx+2]
    mov      es, ax
    mov      si, word ptr [bx]
    mov      di, offset srcBlock
    call     near ptr moveMemory
    mov      ax, word ptr [bx+4]
    mov      es, ax
    xor      si, si
    mov      di, offset destBlock
    call     near ptr moveMemory
    mov      bx, offset srcBlock
    mov      ax, word ptr [bx]
    add      word ptr [di], ax
    mov      ax, word ptr [bx+2]
    adc      word ptr [di+2], ax
    sub      word ptr [di], 1
    sbb      word ptr [di+2], 0
    ret
compareBlock:
    mov      ax, word ptr [bx+2]
    cmp      ax, word ptr [si+2]
    jne      done2
    mov      ax, word ptr [bx]
    cmp      ax, word ptr [si]
done2:
    ret
prevAddress:
    dec      cx
    jae      done3
    mov      ax, ds
    dec      ax
    mov      ds, ax
done3:
    ret
nextAddress:
    inc      dx
    jne      done4
    mov      ax, es
    inc      ax
    mov      es, ax
done4:
    ret
restoreBlock:
    push     ds
    call     near ptr readBlockInfo
    mov      bx, dx
    cmp      word ptr [bx+4], 0
    jne      branch2
    pop      ds
    stc
    ret
branch2:
    call     near ptr loadBlock
    mov      bx, offset destBlock
    mov      si, offset rangeStart
    call     near ptr compareBlock
    jb       loadPtr
    mov      bx, offset srcBlock
    mov      si, offset rangeEnd
    call     near ptr compareBlock
    jbe      load3
loadPtr:
    les      dx, dword ptr ds:srcBlock
    lds      cx, dword ptr ds:destBlock
    call     near ptr transferRange
    jmp      near ptr done5
load3:
    mov      bx, offset srcBlock
    mov      si, offset rangeStart
    call     near ptr compareBlock
    jb       load4
    mov      bx, offset destBlock
    mov      si, offset rangeEnd
    call     near ptr compareBlock
    ja       load4
    les      dx, dword ptr ds:srcBlock
    lds      cx, dword ptr ds:destBlock
    call     near ptr skipRange
    jmp      short done5
    nop
load4:
    mov      bx, offset srcBlock
    mov      si, offset rangeStart
    call     near ptr compareBlock
    ja       setup4
    mov      bx, offset destBlock
    mov      si, offset rangeEnd
    call     near ptr compareBlock
    ja       setup3
    push     ds
    les      dx, dword ptr ds:srcBlock
    lds      cx, dword ptr ds:rangeStart
    call     near ptr prevAddress
    call     near ptr transferRange
    pop      ds
    les      dx, dword ptr ds:rangeStart
    lds      cx, dword ptr ds:destBlock
    call     near ptr skipRange
    jmp      short done5
    nop
setup3:
    push     ds
    les      dx, dword ptr ds:srcBlock
    lds      cx, dword ptr ds:rangeStart
    call     near ptr prevAddress
    call     near ptr transferRange
    pop      ds
    push     ds
    les      dx, dword ptr ds:rangeStart
    lds      cx, dword ptr ds:rangeEnd
    call     near ptr skipRange
    pop      ds
    les      dx, dword ptr ds:rangeEnd
    call     near ptr nextAddress
    lds      cx, dword ptr ds:destBlock
    call     near ptr transferRange
    jmp      short done5
    nop
setup4:
    push     ds
    les      dx, dword ptr ds:srcBlock
    lds      cx, dword ptr ds:rangeEnd
    call     near ptr skipRange
    pop      ds
    les      dx, dword ptr ds:rangeEnd
    call     near ptr nextAddress
    lds      cx, dword ptr ds:destBlock
    call     near ptr transferRange
done5:
    pop      ds
    clc
    ret
rewindSwap:
    xor      ax, ax
    mov      word ptr ds:storePos, ax
    mov      word ptr ds:storePosHi, ax
    mov      al, byte ptr ds:storeType
    cmp      al, 2
    je       load5
    clc
    ret
load5:
    mov      dx, offset swapFile
    mov      ax, 3d02h
    int      21h
    mov      word ptr ds:storeHandle, ax
    ret
setBlockRange:
    mov      di, offset rangeStart
    mov      ax, cs
    mov      es, ax
    mov      si, offset execArgs
    call     near ptr moveMemory
    mov      di, offset rangeEnd
    mov      si, offset residentEnd
    call     near ptr moveMemory
    call     near ptr rewindSwap
    jae      again10
    mov      ax, 4cffh
    int      21h
again10:
    call     near ptr restoreBlock
    jae      again10
    mov      ax, word ptr ds:execArgs
    mov      ds, ax
    mov      ax, word ptr cs:argOffset
    mov      bx, word ptr cs:argSegment
    mov      ss, ax
    mov      sp, bx
    pop      ax
    jmp      near ptr branch8
    db       'SSSSSSSSSSSSSSSSSSSSSSSS'
    db       'SSSSSSSSSSSSSSSSSSSSSSSS'
    db       'SSSSSSSSSSSSSSSSSSSSSSSS'
    db       'SSSSSSSSSSSSSSSSSSSSSSSS'
    db       'SSSSSSSSSSSSSSSSSSSSSSSS'
    db       'SSSSSSSSSSSSSSSSSSSSSSSS'
    db       'SSSSSSSSSSSSSSSSSSSSSSSS'
    db       'SSSSSSSSSSSSSSSSSSSSSSSS'
    db       'SSSSSSSSSSSSSSSSSSSSSSSS'
    db       'SSSSSSSSSSSSSSSSSSSSSSSS'
stubEnd label word  ; End of resident swap code
    db       1 dup (0)
residentEnd:
    nop
resetPosition:
    xor      bx, bx
    mov      word ptr cs:storePos, bx
    mov      word ptr cs:storePosHi, bx
    test     word ptr [bp+8], 4
    jne      setup5
    call     near ptr checkSpace
    jb       branch3
    call     near ptr calcEmsPages
    jb       branch3
again11:
    mov      byte ptr cs:storeType, 0
    clc
    ret
branch3:
    call     near ptr checkXms
    jb       setup5
    call     near ptr calcXmsSize
    jb       setup5
    mov      byte ptr cs:storeType, 1
    clc
    ret
setup5:
    push     ax
    push     dx
    call     near ptr initExec
    jb       done7
    mov      word ptr cs:storeHandle, ax
    mov      byte ptr cs:storeType, 2
    pop      cx
    pop      dx
    mov      bx, ax
    mov      ax, 4200h
    int      21h
    jb       load6
    push     ax
    push     dx
    xor      cx, cx
    mov      ah, 40h
    int      21h
    jb       done6
    mov      dx, cx
    mov      ax, 4202h
    int      21h
    jb       done6
    pop      bx
    pop      cx
    cmp      ax, cx
    jne      load6
    cmp      bx, dx
    jne      load6
    mov      bx, word ptr cs:storeHandle
    xor      cx, cx
    xor      dx, dx
    mov      ax, 4200h
    int      21h
    jb       load6
    ret
done6:
    pop      dx
    pop      ax
load6:
    mov      ah, 3eh
    int      21h                          ; close the swap file
    call     near ptr setExecArgs
    stc
    ret
done7:
    pop      dx
    pop      ax
    ret
selectStore:
    mov      al, byte ptr cs:storeType
    cmp      al, 2
    jne      done8
    mov      bx, word ptr cs:storeHandle
    mov      ah, 3eh
    int      21h
done8:
    ret
endBlockList:
    mov      bx, 50a4h
    mov      word ptr [bx+4], 0
    mov      cx, 6
    mov      dx, bx
    mov      bx, word ptr cs:storeHandle
    call     near ptr freeStore
    ret
freeStore:
    push     si
    push     di
    mov      al, byte ptr cs:storeType
    cmp      al, 0
    jne      check2
    call     near ptr allocEms
    jmp      short done9
    nop
check2:
    cmp      al, 1
    jne      load7
    call     near ptr allocXms
    jmp      short done9
    nop
load7:
    mov      ah, 40h
    int      21h
done9:
    pop      di
    pop      si
    ret
saveFarPtr:
    mov      bx, 50a4h
    mov      word ptr [bx], si
    mov      ax, es
    mov      word ptr [bx+2], ax
    cmp      word ptr es:[si+1], 0
    jne      load8
    mov      ax, 1
    jmp      short store
    nop
load8:
    mov      ax, word ptr es:[si+3]
    inc      ax
store:
    mov      word ptr [bx+4], ax
    mov      dx, bx
    mov      cx, 6
    mov      bx, word ptr cs:storeHandle
    call     near ptr freeStore
    ret
blockSize:
    cmp      ax, 0
    jne      setup6
    cmp      cx, 0fc00h
    jb       branch4
setup6:
    push     ax
    push     cx
    mov      cx, 0fc00h
    call     near ptr freeStore
    mov      ax, ds
    add      ax, 0fc0h
    mov      ds, ax
    pop      cx
    pop      ax
    sub      cx, 0fc00h
    sbb      ax, 0                        ; carry into the high word
    jmp      short blockSize
branch4:
    call     near ptr freeStore
    ret
writeBlockInfo:
    push     cx
    push     ds
    call     near ptr calcSize
    call     near ptr saveFarPtr
    mov      bx, dx
    mov      cx, word ptr [bx+4]
    mov      ax, es
    mov      ds, ax
    xor      ax, ax
    shl      cx, 1
    rcl      ax, 1
    shl      cx, 1
    rcl      ax, 1
    shl      cx, 1
    rcl      ax, 1
    shl      cx, 1
    rcl      ax, 1
    mov      dx, si
    mov      bx, word ptr cs:storeHandle
    call     near ptr blockSize
    pop      ds
    pop      cx
    ret
getDosList:
    push     ds
    mov      ah, 52h
    int      21h                          ; get the DOS list of lists
    mov      ax, word ptr es:[bx-2]
    xor      si, si
    xor      cx, cx
again12:
    mov      ds, ax
    inc      cx
    cmp      byte ptr [si], 5ah
    je       done10
    add      ax, word ptr [si+3]
    inc      ax
    jmp      short again12
done10:
    pop      ds
    mov      ax, cx
    ret
calcSize:
    push     cx
    push     dx
    mov      dx, ax
    mov      ah, 52h
    int      21h
    mov      ax, word ptr es:[bx-2]
    xor      si, si
    xor      cx, cx
again13:
    mov      es, ax
    inc      cx
    cmp      cx, dx
    je       done11
    add      ax, word ptr es:[si+3]
    inc      ax
    jmp      short again13
done11:
    pop      dx
    pop      cx
    ret
splitPage:
    push     ax
    xor      ah, ah
    mov      cl, 4
    div      cl
    mov      cl, ah
    xor      ah, ah
    mov      bx, 4baah
    add      bx, ax
    xor      ch, ch
    shl      cl, 1
    mov      dl, byte ptr [bx]
    mov      al, 0fch
    rol      al, cl
    and      dl, al
    pop      ax
    mov      al, ah
    shl      al, cl
    or       dl, al
    mov      byte ptr [bx], dl
    ret
pageCount:
    xor      ah, ah
    mov      cl, 4
    div      cl
    mov      cl, ah
    xor      ah, ah
    mov      bx, 4baah
    add      bx, ax
    xor      ch, ch
    shl      cl, 1
    mov      ah, byte ptr [bx]
    shr      ah, cl
    and      ah, 3
    ret
    push     bp
    mov      bp, sp
    push     si
    push     di
    push     ds
    mov      ax, cs
    mov      es, ax
    lds      si, dword ptr [bp+6]
    mov      di, offset swapFile
again14:
    lodsb
    stosb
    cmp      al, 0
    jne      again14
    pop      ds
    pop      di
    pop      si
    pop      bp
    retf
    push     bp
    mov      bp, sp
    and      byte ptr cs:execState, 1
    jne      load9
    mov      al, byte ptr cs:returnMode
    jmp      short clearReg
    nop
load9:
    mov      al, byte ptr cs:exitCode
clearReg:
    xor      ah, ah
    pop      bp
    retf
    push     bp
    mov      bp, sp
    mov      al, byte ptr [bp+6]
    mov      ah, byte ptr [bp+8]
    call     near ptr splitPage
    pop      bp
    retf
; Swap out the terminal while running an external program.
_SwapExec label far
    push     bp
    mov      bp, sp
    sub      sp, 4
    push     si
    push     di
    push     es
    call     near ptr checkBios
    mov      ax, 2
    jae      setup7
    jmp      near ptr done14
setup7:
    push     ds
    lds      si, dword ptr [bp+0ah]
    mov      ax, cs
    mov      es, ax
    mov      di, 0fdh
    xor      cx, cx
    cmp      byte ptr [si], 0
    jne      again15
    mov      ax, 17dh
    mov      word ptr cs:stubFlags, ax
    jmp      short done12
    nop
again15:
    lodsb
    cmp      al, 0
    je       load10
    stosb
    inc      cx
    jmp      short again15
load10:
    mov      al, 0dh
    stosb
    add      cl, 3
    mov      byte ptr cs:commandTail, cl
    mov      ax, 0f9h
    mov      word ptr cs:stubFlags, ax
done12:
    pop      ds
    mov      ax, word ptr [bp+6]
    cmp      ax, 0ffffh                   ; test for -1
    je       load11
    mov      bx, 40h
    imul     bx
    add      ax, 2
    mov      word ptr [bp+6], ax
load11:
    mov      ah, 51h
    int      21h
    mov      di, bx
    push     di
    mov      es, bx
    mov      ax, word ptr es:[2ch]
    mov      word ptr _SwapSize, ax
    call     near ptr findShell
    pop      di
    mov      ax, 1
    jae      branch5
    jmp      near ptr done14
branch5:
    call     near ptr getDosList
    mov      word ptr [bp-4], ax
    mov      cx, ax
    call     near ptr calcSize
    mov      ax, es
    add      ax, word ptr es:[si+3]
    inc      ax
    mov      word ptr cs:arenaEnd, ax
    mov      word ptr [bp-2], 0
again16:
    mov      ax, cx
    call     near ptr calcSize
    mov      ax, word ptr es:[si+1]
    cmp      ax, 0
    je       load12
    cmp      ax, di
    jne      load13
    dec      ax
    mov      bx, es
    cmp      ax, bx
    ja       load13
load12:
    mov      word ptr cs:firstMcb, es
    dec      cx
    mov      ax, word ptr es:[si+3]
    inc      ax
    add      word ptr [bp-2], ax
    mov      ax, word ptr [bp-2]
    cmp      ax, word ptr [bp+6]
    jb       again16
load13:
    mov      ax, word ptr cs:firstMcb
    inc      ax
    mov      word ptr cs:stubSegment, ax
    mov      ax, word ptr cs:stubSegment
    cmp      ax, di
    jne      load14
    mov      ax, word ptr [bp-2]
    mov      bx, 700h
    shr      bx, 1
    shr      bx, 1
    shr      bx, 1
    shr      bx, 1
    sub      ax, bx
    mov      word ptr [bp-2], ax
    add      word ptr cs:stubSegment, 0fh
load14:
    mov      ax, word ptr [bp+6]
    cmp      ax, 0ffffh
    je       setup8
    cmp      ax, word ptr [bp-2]
    jbe      setup8
    mov      ax, 5
    jmp      near ptr done14
setup8:
    push     cx
    mov      ax, cx
    call     near ptr checkArena
    jae      branch6
    pop      cx
    jmp      near ptr done14
branch6:
    call     near ptr saveDrive
    pop      cx
    push     cx
    xor      dx, dx
    mov      ax, cx
    call     near ptr copyArgs
    call     near ptr saveDisplay
    cmp      dx, 0
    je       done13
    call     near ptr paraToLength
    call     near ptr resetPosition
    jae      done13
    pop      cx
    call     near ptr getSwapPath
    call     near ptr restoreDrive
    mov      ax, 8
    jmp      near ptr done14
done13:
    pop      cx
    mov      ax, word ptr cs:firstMcb
    mov      es, ax
    cmp      word ptr es:[1], 0
    je       testFlag
    mov      di, word ptr [bp-4]
again17:
    inc      cx
    mov      ax, cx
    push     di
    call     near ptr writeBlockInfo
    pop      di
    cmp      di, cx
    jne      again17
    call     near ptr endBlockList
testFlag:
    test     word ptr [bp+8], 1
    je       branch7
    mov      ax, word ptr _SwapCount
    cmp      ax, 0
    je       load15
    call     ax
load15:
    mov      ax, word ptr _SwapResult
    cmp      ax, 0
    je       branch7
    call     ax
branch7:
    call     near ptr selectStore
    test     word ptr [bp+8], 2
    je       load16
    mov      ah, 0fh
    int      10h                          ; call the video BIOS
    cmp      al, 7
    je       clearReg2
    cmp      al, 4
    jl       clearReg2
    mov      al, 3
clearReg2:
    xor      ah, ah
    int      10h
load16:
    mov      ax, word ptr cs:firstMcb
    mov      es, ax
    cmp      word ptr es:[1], 0
    jne      load17
    push     ds
    mov      ax, cs
    mov      ds, ax
    call     near ptr getDosVector
    call     near ptr runChild
    call     near ptr restoreDosVector
    call     near ptr rewindSwap
    pop      ds
    jae      branch8
    call     near ptr getSwapPath
    call     near ptr restoreDrive
    mov      ax, 7
    jmp      short done14
    nop
load17:
    mov      ax, word ptr cs:stubSegment
    inc      ax
    mov      es, ax
    call     near ptr initStub
branch8:
    call     near ptr getSwapPath
    call     near ptr restoreDrive
    test     word ptr [bp+8], 8
    je       testFlag2
    xor      ah, ah
    int      16h                          ; ask the keyboard BIOS
testFlag2:
    test     word ptr [bp+8], 1
    je       branch9
    mov      ax, word ptr _SwapLimit
    cmp      ax, 0
    je       load18
    call     ax
load18:
    mov      ax, word ptr _SwapStatus
    cmp      ax, 0
    je       branch9
    call     ax
branch9:
    call     near ptr releaseStore
    cmp      word ptr cs:execResult, 0
    je       clearReg3
    mov      ax, 6
    jmp      short done14
    nop
clearReg3:
    xor      ax, ax
done14:
    pop      es
    pop      di
    pop      si
    mov      sp, bp
    pop      bp
    retf

initStub:
    mov      ax, cs
    mov      word ptr cs:stackSegment, ax
    mov      ax, ds
    mov      word ptr cs:execArgs, ax
    mov      ax, ss
    mov      word ptr cs:argOffset, ax
    mov      ax, sp
    mov      word ptr cs:argSegment, ax
    xor      di, di
    mov      si, 5
    mov      cl, 4
    shr      si, cl
    shl      si, cl
    mov      cx, 5f0h
    sub      cx, si
    inc      cx
    mov      ax, cs
    mov      ds, ax
    rep movsb
    mov      ax, es
    mov      dx, 4
    mov      bx, 5
    mov      cl, 4
    shr      bx, cl
    sub      ax, bx
    mov      ds, ax
    mov      word ptr cs:table+3, ax
    mov      word ptr cs:table+1, dx
    jmp      short load19
    nop
load19:
    mov      bx, offset stubEnd
    mov      ss, ax
    mov      sp, bx
table:
    db       0eah, 0, 0, 0, 0   ; far jump to relocated code
findShell:
    mov      si, 509bh
    call     near ptr scanEnvironment
    jb       done15
    mov      si, 0a9h
again18:
    mov      al, byte ptr es:[di]
    mov      byte ptr cs:[si], al
    inc      si
    inc      di
    or       al, al
    jne      again18
done15:
    ret
scanEnvironment:
    mov      es, word ptr _SwapSize
    xor      di, di
again19:
    mov      bx, si
    cmp      byte ptr es:[di], 0
    jne      again20
    stc
    ret
again20:
    mov      al, byte ptr [bx]
    or       al, al
    je       done16
    cmp      al, byte ptr es:[di]
    jne      clearReg4
    inc      bx
    inc      di
    jmp      short again20
done16:
    ret
clearReg4:
    xor      al, al
    mov      cx, 0ffffh
    cld                                   ; move towards higher addresses
    repne scasb
    jmp      short again19
initExec:
    push     ds
    mov      ax, cs
    mov      ds, ax
    mov      es, ax
    mov      si, offset swapFile
    cmp      byte ptr [si], 0
    jne      load20
    mov      ah, 19h
    int      21h
    mov      dl, al
    inc      dl
    add      al, 41h
    mov      si, offset swapFile
    mov      byte ptr [si], al
    add      si, 3
    mov      ah, 47h
    int      21h
load20:
    mov      ax, 3000h
    int      21h
    cmp      al, 3
    jb       load21
    mov      ax, cs
    mov      ds, ax
    mov      dx, offset swapFile
    mov      cx, 0
    mov      ah, 5ah
    int      21h
    pop      ds
    ret
load21:
    mov      si, offset swapFile
again21:
    lodsb
    cmp      al, 0
    jne      again21
    mov      di, si
    dec      di
    mov      al, 5ch
    cmp      byte ptr [di-1], al
    je       load22
    stosb
load22:
    mov      si, offset swapMask
    mov      cx, 0dh
    rep movsb
    sub      di, 6
    mov      dx, offset swapFile
again22:
    mov      ax, 3d02h
    int      21h
    jb       load23
    mov      bx, ax
    mov      ah, 3eh
    cmp      byte ptr [di], 5ah
    jne      advance
    dec      di
advance:
    inc      byte ptr [di]
    jmp      short again22
load23:
    mov      ah, 3ch
    mov      cx, 0
    int      21h
    pop      ds
    ret
setExecArgs:
    push     ds
    mov      ax, cs
    mov      ds, ax
    mov      dx, offset swapFile
    mov      ah, 41h
    int      21h                          ; remove the swap file
    mov      bx, offset swapFile
    mov      byte ptr [bx], 0
    pop      ds
    ret
copyArgs:
    mov      cx, ax
    mov      di, word ptr [bp-4]
    inc      cx
    mov      ax, cx
    call     near ptr calcSize
    cmp      word ptr es:[1], 0
    je       done17
    jne      adjust
again23:
    inc      cx
    mov      ax, cx
    call     near ptr calcSize
    cmp      word ptr es:[1], 0
    jne      adjust
    inc      dx
    jmp      short advance2
    nop
adjust:
    add      dx, word ptr es:[3]
    inc      dx
advance2:
    inc      dx
    cmp      di, cx
    jne      again23
done17:
    ret
saveDisplay:
    test     word ptr [bp+8], 1
    je       done20
    push     dx
    call     near ptr checkVideo
    mov      ax, word ptr _SwapTable
    cmp      ax, 0
    je       done18
    call     ax
done18:
    pop      dx
    add      dx, ax
    push     dx
    mov      ax, word ptr _SwapCalls
    cmp      ax, 0
    je       done19
    call     ax
done19:
    pop      dx
    add      dx, ax
done20:
    ret
paraToLength:
    mov      ax, dx
    xor      dx, dx
    shl      ax, 1
    rcl      dx, 1
    shl      ax, 1
    rcl      dx, 1
    shl      ax, 1
    rcl      dx, 1
    shl      ax, 1
    rcl      dx, 1
    ret
saveDrive:
    mov      ah, 19h
    int      21h                          ; remember the current drive
    mov      byte ptr _SwapBuffer, al
    inc      al
    mov      dl, al
    mov      si, 4c3fh
    mov      ah, 47h
    int      21h
    ret
restoreDrive:
    mov      dl, byte ptr _SwapBuffer
    mov      ah, 0eh
    int      21h
    mov      dx, 4c3eh
    mov      ah, 3bh
    int      21h
    ret
checkArena:
    mov      cx, ax
    inc      cx
    mov      ax, cx
    call     near ptr calcSize
    cmp      word ptr es:[1], 0
    jne      clearReg5
    clc
    ret
clearReg5:
    xor      si, si
    mov      di, 4bedh
    call     near ptr moveMemory
again24:
    mov      ax, cx
    call     near ptr calcSize
    cmp      word ptr es:[1], 0
    je       clearReg6
    inc      cx
    cmp      word ptr [bp-4], cx
    jae      again24
    mov      ax, es
    add      ax, word ptr es:[3]
    mov      es, ax
clearReg6:
    xor      si, si
    mov      di, 4bf1h
    call     near ptr moveMemory
    mov      word ptr _SwapPath, 0
    xor      dh, dh
again25:
    mov      al, dh
    call     near ptr pageCount
    cmp      ah, 0
    je       advance3
    mov      ah, 35h
    mov      al, dh
    int      21h
    mov      si, bx
    mov      di, 4bf5h
    call     near ptr moveMemory
    mov      bx, 4bf5h
    mov      si, 4bedh
    call     near ptr compareBlock
    jb       advance3
    mov      si, 4bf1h
    call     near ptr compareBlock
    ja       advance3
    mov      al, dh
    call     near ptr pageCount
    cmp      ah, 1
    jne      check3
    mov      ax, 3
    stc
    ret
check3:
    cmp      word ptr _SwapPath, 10h
    jne      load24
    mov      ax, 4
    stc
    ret
load24:
    mov      ah, 35h
    mov      al, dh
    int      21h
    mov      si, 4bfdh
    add      si, word ptr _SwapPath
    mov      word ptr [si], bx
    mov      word ptr [si+2], es
    add      word ptr _SwapPath, 4
    push     ds
    push     dx
    mov      al, dh
    mov      dx, word ptr _SwapHandle
    mov      bx, 0f000h
    mov      ds, bx
    mov      ah, 25h
    int      21h
    pop      dx
    pop      ds
    mov      al, dh
    mov      ah, 3
    call     near ptr splitPage
advance3:
    inc      dh
    cmp      dh, 0
    jne      again25
    clc
    ret
getSwapPath:
    mov      word ptr _SwapPath, 0
    xor      dh, dh
again26:
    mov      al, dh
    call     near ptr pageCount
    cmp      ah, 3
    jne      advance4
    push     ds
    push     dx
    mov      al, dh
    mov      si, 4bfdh
    add      si, word ptr _SwapPath
    lds      dx, dword ptr [si]
    mov      ah, 25h
    int      21h
    pop      dx
    pop      ds
    add      word ptr _SwapPath, 4
advance4:
    inc      dh
    cmp      dh, 0
    jne      again26
    ret
checkSpace:
    push     ax
    push     dx
    mov      dx, 5092h
    mov      ax, 3d00h
    int      21h
    jb       branch10
    mov      bx, ax
    mov      ax, 4400h
    int      21h
    jb       load25
    and      dx, 80h
    je       load25
    mov      ax, 4407h
    int      21h
    jb       load25
    or       al, al
    je       load25
    mov      ah, 3eh
    int      21h                          ; close the swap file
    jb       load25
    mov      ah, 41h
    int      67h
    cmp      ah, 0
    jne      branch10
    mov      word ptr cs:pageFrame, bx
    clc
    pop      dx
    pop      ax
    ret
load25:
    mov      ah, 3eh
    int      21h
branch10:
    stc
    pop      dx
    pop      ax
    ret
calcEmsPages:
    push     ax
    push     dx
    mov      cx, 4000h
    div      cx
    cmp      dx, 0
    je       load26
    inc      ax
load26:
    mov      bx, ax
    mov      ah, 43h
    int      67h
    cmp      ah, 0
    jne      branch11
    mov      word ptr cs:storeHandle, dx
    clc
    pop      dx
    pop      ax
    ret
branch11:
    stc
    pop      dx
    pop      ax
    ret
allocEms:
    push     di
    push     si
    push     dx
    push     es
    mov      word ptr cs:pageOffset, dx
    mov      word ptr cs:chunkLeft, cx
again27:
    les      ax, dword ptr cs:storePos
    mov      dx, es
    mov      cx, 4000h
    div      cx
    push     dx
    mov      dx, bx
    mov      bx, ax
    mov      ax, 4400h
    int      67h
    cmp      ah, 0
    inc      bx
    mov      ax, 4401h
    int      67h
    inc      bx
    mov      ax, 4402h
    int      67h
    inc      bx
    mov      ax, 4403h
    int      67h
    pop      di
    mov      cx, 0ffffh
    sub      cx, di
    mov      ax, word ptr cs:chunkLeft
    cmp      ax, cx
    ja       setup9
    mov      cx, ax
setup9:
    push     cx
    mov      si, word ptr cs:pageOffset
    mov      ax, word ptr cs:pageFrame
    mov      es, ax
    rep movsb                             ; copy the block
    pop      cx
    add      word ptr cs:pageOffset, cx
    sub      word ptr cs:chunkLeft, cx
    push     dx
    les      ax, dword ptr cs:storePos
    mov      dx, es
    add      ax, cx
    adc      dx, 0
    mov      word ptr cs:storePos, ax
    mov      word ptr cs:storePosHi, dx
    pop      bx
    cmp      word ptr cs:chunkLeft, 0
    je       done21
    jmp      short again27
done21:
    pop      es
    pop      dx
    pop      si
    pop      di
    ret
freeEms:
    mov      dx, word ptr cs:storeHandle
    mov      ah, 45h
    int      67h
    ret
checkXms:
    push     ax
    mov      ax, 4300h
    int      2fh
    cmp      al, 80h
    jne      done22
    push     bx
    push     es
    mov      ax, 4310h
    int      2fh
    mov      word ptr cs:xmsDriver, bx
    mov      word ptr cs:xmsSegment, es
    pop      es
    pop      bx
    pop      ax
    clc
    ret
done22:
    pop      ax
    stc
    ret
calcXmsSize:
    push     ax
    push     dx
    mov      cx, 400h
    div      cx
    cmp      dx, 0
    je       load27
    inc      ax
load27:
    mov      dx, ax
    mov      ah, 9
    call     dword ptr cs:xmsDriver
    cmp      ax, 0
    je       branch12
    mov      word ptr cs:storeHandle, dx
    clc
    pop      dx
    pop      ax
    ret
branch12:
    stc
    pop      dx
    pop      ax
    ret
allocXms:
    push     bx
    push     dx
    push     di
    push     si
    push     ds
    push     es
    mov      di, ds
    mov      ax, cs
    mov      ds, ax
    mov      ax, di
    mov      si, offset xmsMove
    mov      word ptr cs:[si], cx
    mov      word ptr cs:[si+2], 0
    mov      word ptr cs:[si+6], dx
    mov      word ptr cs:[si+8], ax
    mov      word ptr cs:[si+4], 0
    mov      word ptr cs:[si+0ah], bx
    mov      ax, word ptr cs:storePos
    mov      word ptr cs:[si+0ch], ax
    mov      ax, word ptr cs:storePosHi
    mov      word ptr cs:[si+0eh], ax
    mov      ah, 0bh
    call     dword ptr cs:xmsDriver
    les      ax, dword ptr cs:storePos
    mov      dx, es
    add      ax, cx
    adc      dx, 0                        ; carry into the high word
    mov      word ptr cs:storePos, ax
    mov      word ptr cs:storePosHi, dx
    pop      es
    pop      ds
    pop      si
    pop      di
    pop      dx
    pop      bx
    ret
freeXms:
    mov      dx, word ptr cs:storeHandle
    mov      ah, 0ah
    call     dword ptr cs:xmsDriver
    ret
releaseStore:
    mov      al, byte ptr cs:storeType
    cmp      al, 0
    jne      check4
    call     near ptr freeEms
    ret
check4:
    cmp      al, 1
    jne      load28
    call     near ptr freeXms
    ret
load28:
    mov      bx, word ptr cs:storeHandle
    mov      ah, 3eh
    int      21h
    call     near ptr setExecArgs
    ret
checkBios:
    push     es
    mov      ax, 0f000h
    mov      es, ax
    mov      al, 0cfh
    mov      di, 0ffffh
    mov      cx, di
    std
again28:
    scasb
    je       advance5
    loop     again28
    cld
    stc
    pop      es
    ret
advance5:
    inc      di
    mov      word ptr _SwapHandle, di
    cld
    clc
    pop      es
    ret
checkVideo:
    push     dx
    push     es
    call     near ptr videoState
    mov      ah, 0fh
    int      10h
    mov      byte ptr _SwapMode, al
    cmp      al, 4
    jb       setup10
    cmp      al, 7
    jne      setup11
    test     byte ptr _SwapMethod, 2
    jne      setup10
    call     near ptr waitRetrace
    cmp      ax, 0f00h
    jg       setup11
setup10:
    push     ds
    pop      es
    mov      cx, 3
    mov      di, 50bch
    xor      ax, ax
    stosw
    mov      cx, 3
    mov      si, 50e6h
    mov      di, 50e0h
    rep movsw                             ; move whole words first
    pop      es
    pop      dx
    ret
setup11:
    push     ds
    pop      es
    cmp      byte ptr _SwapMode, 7
    jne      load29
    mov      al, 2
    jmp      short load30
    nop
load29:
    mov      al, byte ptr _SwapMethod
    and      al, 0fdh
load30:
    mov      si, 50c2h
    shr      al, 1
again29:
    shr      al, 1
    jb       load31
    add      si, 6
    jmp      short again29
load31:
    mov      di, 50bch
    mov      cx, 3
    rep movsw
    mov      al, byte ptr _SwapMode
    sub      al, 4
    cmp      al, 9
    jb       load32
    sub      al, 5
load32:
    mov      cl, 6
    mul      cl
    mov      si, 50ech
    add      si, ax
    mov      di, 50e0h
    mov      cx, 3
    rep movsw
    pop      es
    pop      dx
    ret
    push     ds
    xor      ax, ax
    mov      ds, ax
    mov      ax, word ptr ds:again6+1
    pop      ds
    add      ax, 1eh
    mov      bx, ax
    mov      cl, 4
    shr      ax, cl
    test     bx, 7
    je       done23
    inc      ax
done23:
    ret
    call     near ptr writeDisk
    mov      bl, byte ptr _SwapMode
    push     ds
    xor      ax, ax
    mov      ds, ax
    mov      dx, word ptr ds:again7+1
    mov      cx, word ptr ds:again6+1
    cmp      bl, 7
    je       load33
    mov      ax, 0b800h
    jmp      short load34
    nop
load33:
    mov      ax, 0b000h
load34:
    mov      ds, ax
    mov      ah, 40h
    call     near ptr diskIO
    pop      ds
    ret
    call     near ptr readDisk
    mov      bl, byte ptr _SwapMode
    push     ds
    xor      ax, ax
    mov      ds, ax
    mov      dx, word ptr ds:again7+1
    mov      cx, word ptr ds:again6+1
    cmp      bl, 7
    je       load35
    mov      ax, 0b800h
    jmp      short load36
    nop
load35:
    mov      ax, 0b000h
load36:
    mov      ds, ax
    mov      ah, 3fh
    call     near ptr diskIO
    pop      ds
    call     near ptr videoData
    ret
diskIO:
    mov      bx, word ptr cs:storeHandle
    cmp      ah, 3fh
    je       dispatch
    jmp      near ptr freeStore
dispatch:
    jmp      near ptr copyBlock
transferScreen:
    push     ds
    mov      cx, word ptr cs:screenLength
    mov      bx, 0b800h
    nop
    mov      ds, bx
    mov      dx, 0
    nop
    call     near ptr diskIO
    pop      ds
    ret
screenLength label word  ; Screen length
    db       1 dup (0)
    inc      ax
readDisk:
    mov      ah, 3fh
    jmp      short setup12
    nop
writeDisk:
    mov      ah, 40h
    jmp      short setup12
    nop
setup12:
    push     ds
    mov      dx, 40h
    mov      ds, dx
    mov      dx, 49h
    mov      cx, 1eh
    call     near ptr diskIO
    pop      ds
    ret
videoData:
    push     ds
    xor      ax, ax
    mov      ds, ax
    mov      ah, 1
    mov      cx, word ptr ds:again8+2
    int      10h                          ; call the video BIOS
    pop      ds
    ret
    mov      ax, 400h
    ret
    mov      ah, 40h
    call     near ptr transferScreen
    ret
    mov      ah, 3fh
    call     near ptr transferScreen
    ret
    mov      ax, 3
    ret
    push     ds
    call     near ptr writeDisk
    push     ds
    pop      es
    mov      di, 4c7eh
    mov      dx, offset again4
    mov      bx, offset again5
    mov      cl, 0ch
again30:
    mov      al, cl
    out      dx, al
    xchg     bx, dx
    in       al, dx
    xchg     bx, dx
    stosb
    inc      cl
    cmp      cl, 10h
    jne      again30
    mov      cx, 4
    mov      dx, 4c7eh
    mov      ah, 40h
    call     near ptr diskIO
    pop      ds
    ret
videoMode:
    xor      ax, ax
    mov      ds, ax
    mov      bl, byte ptr ds:again9+1
    push     bx
    and      bl, 1fh
    xor      bh, bh
    mov      ah, 0bh
    int      10h
    pop      bx
    mov      cl, 5
    shr      bl, cl
    and      bl, 1
    mov      bh, 1
    mov      ah, 0bh
    int      10h
    ret
    mov      al, byte ptr _SwapMode
    xor      ah, ah
    int      10h
    push     ds
    call     near ptr readDisk
    mov      al, byte ptr _SwapState
    mov      ah, 5
    int      10h
    call     near ptr videoData
    call     near ptr videoMode
    pop      ds
    mov      cx, 4
    mov      dx, 4c7eh
    mov      ah, 3fh
    call     near ptr diskIO
    mov      si, 4c7eh
    mov      dx, offset again4
    mov      bx, offset again5
    mov      cl, 0ch
again31:
    mov      al, cl
    out      dx, al
    xchg     bx, dx
    lodsb
    out      dx, al
    xchg     bx, dx
    inc      cl
    cmp      cl, 10h
    jne      again31
    ret
setVideoPage:
    mov      bh, ah
    mov      al, 5
    nop
    mov      dx, 3ceh                     ; EGA graphics controller
    nop
    out      dx, al
    inc      dx
    mov      al, 0
    nop
    out      dx, al
    mov      dx, 3ceh
    nop
    mov      al, 5
    nop
    out      dx, al
    inc      dx
    mov      al, 0
    out      dx, al
    mov      dx, 3ceh
    nop
    mov      al, 3
    nop
    out      dx, al
    inc      dx
    mov      al, 0
    out      dx, al
    mov      dx, 3ceh
    nop
    mov      al, 1
    nop
    out      dx, al
    inc      dx
    mov      al, 0
    out      dx, al
    mov      dx, 3ceh
    nop
    mov      al, 8
    nop
    out      dx, al
    inc      dx
    mov      al, 0ffh
    out      dx, al
    mov      cx, 3
again32:
    push     cx
    push     cs
    pop      ds
    cmp      bh, 40h
    jne      load37
    mov      al, 4
    nop
    mov      dx, 3ceh
    nop
    out      dx, al
    inc      dx
    mov      al, cl
    out      dx, al
    jmp      short load38
    nop
load37:
    mov      dx, 3c4h                     ; EGA sequencer
    nop
    mov      al, 2
    nop
    out      dx, al
    inc      dx
    mov      al, 1
    shl      al, cl
    out      dx, al
load38:
    mov      dx, 0
    mov      ax, 0a000h
    mov      ds, ax
    mov      cx, 8
again33:
    push     cx
    mov      cx, 2000h
    mov      ah, bh
    push     bx
    push     dx
    call     near ptr diskIO
    pop      dx
    pop      bx
    add      dx, 2000h
    pop      cx
    loop     again33
    pop      cx
    dec      cx
    jns      again32
    ret
    mov      ax, 4000h
    ret
    push     ds
    mov      ah, 40h
    call     near ptr setVideoPage
    pop      ds
    ret
    push     ds
    mov      ah, 3fh
    call     near ptr setVideoPage
    pop      ds
    ret
    mov      ax, 4
    ret
    call     near ptr writeDisk
    push     ds
    pop      es
    mov      di, 4c7eh
    mov      dx, word ptr ss:[50ach]
    mov      al, 0ch
    out      dx, al
    inc      dx
    in       al, dx
    stosb
    dec      dx
    mov      al, 0dh
    out      dx, al
    inc      dx
    in       al, dx
    stosb
    dec      dx
    mov      al, 0eh
    out      dx, al
    inc      dx
    in       al, dx
    stosb
    dec      dx
    mov      al, 0fh
    out      dx, al
    inc      dx
    in       al, dx
    stosb
    mov      cx, 4
    mov      dx, 4c7eh
    mov      ah, 40h
    call     near ptr diskIO
    mov      cx, 11h
    mov      dx, 507eh
    mov      ah, 40h
    jmp      near ptr diskIO
    mov      al, byte ptr _SwapMode
    xor      ah, ah
    int      10h                          ; call the video BIOS
    call     near ptr readDisk
    call     near ptr videoData
    push     cs
    pop      ds
    mov      cx, 4
    mov      dx, 4c7eh
    mov      ah, 3fh
    call     near ptr diskIO
    mov      si, 4c7eh
    mov      dx, word ptr ss:[50ach]
    mov      al, 0ch
    inc      dx
    lodsb
    out      dx, al
    dec      dx
    mov      al, 0dh
    inc      dx
    lodsb
    out      dx, al
    dec      dx
    mov      al, 0eh
    inc      dx
    lodsb
    out      dx, al
    dec      dx
    mov      al, 0fh
    inc      dx
    lodsb
    out      dx, al
    mov      cx, 11h
    mov      dx, 507eh
    mov      ah, 3fh
    call     near ptr diskIO
    push     ds
    pop      es
    xor      al, al
    mov      cx, 11h
    mov      di, 507eh
    repe scasb
    je       done24
    mov      dx, 507eh
    mov      ax, 1002h
    int      10h
done24:
    ret
findVideoArea:
    mov      si, 4
    mov      dx, ax
again34:
    mov      cx, si
    mov      ax, 1c00h
    int      10h
    cmp      bx, 10h
    mov      cl, 6
    shl      bx, cl
    mov      di, bx
    cmp      dh, 40h
    jne      branch13
    mov      ax, 1c01h
    call     near ptr biosVideoState
    call     near ptr moveVideoState
    jmp      short shift
    nop
branch13:
    call     near ptr moveVideoState
    mov      ax, 1c02h
    call     near ptr biosVideoState
shift:
    sar      si, 1
    jne      again34
    ret
biosVideoState:
    push     ds
    pop      es
    mov      cx, si
    mov      bx, 4c7eh
    int      10h                          ; call the video BIOS
    ret
moveVideoState:
    mov      cx, di
    mov      ah, dh
    push     dx
    mov      dx, 4c7eh
    call     near ptr diskIO
    pop      dx
    ret
    xor      dx, dx
    mov      cx, 4
again35:
    mov      ax, 1c00h
    int      10h
    add      dx, bx
    sar      cx, 1
    jne      again35
    mov      ax, dx
    mov      cl, 2
    shl      ax, cl
    ret
    push     cs
    pop      es
    mov      ah, 40h
    call     near ptr findVideoArea
    ret
    mov      ah, 3fh
    call     near ptr findVideoArea
    ret
waitRetrace:
    mov      dx, 3bah
again36:
    in       al, dx
    test     al, 80h
    jne      again36
    cli                                   ; hold off interrupts
    inc      dl
    out      dx, al
    dec      dl
again37:
    in       al, dx
    test     al, 80h
    je       again37
again38:
    in       al, dx
    test     al, 80h
    jne      again38
    dec      dx
    out      dx, al
    sti
    mov      dl, 0b4h
    mov      al, 10h
    out      dx, al
    inc      dx
    in       al, dx
    dec      dx
    mov      ah, al
    mov      al, 11h
    out      dx, al
    inc      dx
    in       al, dx
    ret
setHercules:
    mov      dx, 3bfh
    mov      al, 1
    cmp      byte ptr _SwapInfo, 0
    je       portIO
    add      al, 2
portIO:
    out      dx, al
    mov      dx, offset again3
    xor      al, al
    out      dx, al
    push     ds
    sub      dl, 4
    push     cs
    pop      ds
    mov      si, offset videoParams
    mov      cx, 9
    nop
again39:
    lodsw
    out      dx, ax
    loop     again39
    pop      ds
    add      dl, 4
    mov      al, 0ah
    cmp      byte ptr _SwapInfo, 0
    je       portIO2
    or       al, 80h
portIO2:
    out      dx, al
    ret
videoParams label word  ; Video params
    db       1 dup (0)
    xor      ax, 2d01h
    add      ch, byte ptr ds:again11+4
    add      al, 5bh
    add      ax, 602h
    push     di
    pop      es
    push     di
    or       word ptr [bp+di], ax
    mov      ax, 1000h
    ret
    push     ds
    mov      ax, 0b000h
    mov      ds, ax
    mov      dx, 0
    nop
    mov      cx, 8000h
    nop
    mov      ah, 40h
    call     near ptr diskIO
    mov      ah, 40h
    call     near ptr transferScreen
    pop      ds
    ret
    push     ds
    mov      ax, 0b000h
    mov      ds, ax
    mov      dx, 0
    nop
    mov      cx, 8000h
    nop
    mov      ah, 3fh
    call     near ptr diskIO
    mov      ah, 3fh
    call     near ptr transferScreen
    pop      ds
    ret
    mov      ax, 3
    ret
    call     near ptr writeDisk
    push     ds
    pop      es
    mov      di, 4c7eh
    mov      dx, offset again
    mov      bx, offset again2
    mov      cl, 0ch
again40:
    mov      al, cl
    out      dx, al
    xchg     bx, dx
    in       al, dx
    xchg     bx, dx
    stosb
    inc      cl
    cmp      cl, 10h
    jne      again40
    mov      cx, 4
    mov      dx, 4c7eh
    mov      ah, 40h
    call     near ptr diskIO
    ret
    call     near ptr readDisk
    call     near ptr setHercules
    mov      cx, 4
    mov      dx, 4c7eh
    mov      ah, 3fh
    call     near ptr diskIO
    mov      si, 4c7eh
    mov      dx, offset again4
    mov      bx, offset again5
    mov      cl, 0ch
again41:
    mov      al, cl
    out      dx, al
    xchg     bx, dx
    lodsb
    out      dx, al
    xchg     bx, dx
    inc      cl
    cmp      cl, 10h
    jne      again41
    ret
    mov      ax, 1000h
    ret
    push     ds
    xor      dx, dx
    mov      cx, 2
    mov      ax, 0a000h
    mov      ds, ax
again42:
    push     cx
    mov      cx, 8000h
    nop
    mov      ah, 40h
    call     near ptr diskIO
    add      dx, 8000h
    pop      cx
    loop     again42
    pop      ds
    ret
    push     ds
    xor      dx, dx
    mov      cx, 8
    mov      ax, 0a000h
    mov      ds, ax
again43:
    push     cx
    mov      cx, 2000h
    nop
    mov      ah, 3fh
    call     near ptr diskIO
    add      dx, 2000h
    pop      cx
    loop     again43
    pop      ds
    ret
    mov      ax, 34h
    ret
    push     es
    call     near ptr writeDisk
    mov      ax, ds
    mov      es, ax
    mov      dx, 4c7eh
    mov      cx, 100h
    xor      bx, bx
    mov      ax, 1017h
    int      10h                          ; call the video BIOS
    mov      dx, 4c7eh
    mov      cx, 300h
    mov      ah, 40h
    call     near ptr diskIO
    mov      di, 4c7eh
    mov      dx, offset again4
    mov      bx, offset again5
    mov      cl, 0
again44:
    mov      al, cl
    cmp      al, 8
    je       advance6
    out      dx, al
    xchg     bx, dx
    in       al, dx
    xchg     bx, dx
    stosb
advance6:
    inc      cl
    cmp      cl, 15h
    jne      again44
    mov      dx, 3d8h
    in       al, dx
    stosb
    mov      cx, 16h
    mov      dx, 4c7eh
    mov      ah, 40h
    call     near ptr diskIO
    pop      es
    ret
    call     near ptr readDisk
    call     near ptr videoData
    push     es
    mov      ax, ds
    mov      es, ax
    mov      dx, 4c7eh
    mov      cx, 300h
    mov      ah, 3fh
    call     near ptr diskIO
    mov      dx, 4c7eh
    mov      cx, 100h
    xor      bx, bx
    mov      ax, 1012h
    int      10h
    mov      cx, 16h
    mov      dx, 4c7eh
    mov      ah, 3fh
    call     near ptr diskIO
    mov      si, 4c7eh
    mov      dx, offset again4
    mov      bx, offset again5
    mov      cl, 0
again45:
    mov      al, cl
    cmp      al, 8
    je       advance7
    out      dx, al
    xchg     bx, dx
    lodsb
    out      dx, al
    xchg     bx, dx
advance7:
    inc      cl
    cmp      cl, 15h
    jne      again45
    lodsb
    mov      dx, 3d8h
    out      dx, al
    pop      es
    ret
videoState:
    call     near ptr getDisplayType
    jb       done25
    call     near ptr videoStateSize
    jb       branch14
    call     near ptr checkEga
branch14:
    call     near ptr checkMono
    jb       done25
    call     near ptr checkColor
done25:
    ret
getDisplayType:
    mov      ax, 1a00h
    int      10h                          ; call the video BIOS
    cmp      al, 1ah
    jne      branch16
    push     bx
    cmp      bl, 0dh
    ja       done26
    xor      bh, bh
    mov      al, byte ptr _SwapOrder[bx]
    or       byte ptr _SwapMethod, al
done26:
    pop      bx
    mov      bl, bh
    cmp      bl, 0dh
    ja       testFlag3
    xor      bh, bh
    mov      al, byte ptr _SwapOrder[bx]
    or       byte ptr _SwapMethod, al
testFlag3:
    test     byte ptr _SwapMethod, 1
    jne      branch15
    call     near ptr checkMono
branch15:
    stc
    ret
branch16:
    clc
    ret
videoStateSize:
    mov      ax, 1c00h
    mov      cx, 4
    int      10h
    cmp      al, 1ch
    jne      branch17
    or       byte ptr _SwapMethod, 20h
    stc
    ret
branch17:
    clc
    ret
checkEga:
    mov      bl, 10h
    mov      ah, 12h
    int      10h
    cmp      bl, 10h
    je       branch18
    or       byte ptr _SwapMethod, 8
    push     es
    mov      ax, 40h
    mov      es, ax
    mov      ax, word ptr es:[63h]
    mov      word ptr _SwapType, ax
    pop      es
    stc
    ret
branch18:
    clc
    ret
checkColor:
    mov      dx, offset again4
    call     near ptr probeCrt
    jb       branch19
    or       byte ptr _SwapMethod, 4
    clc
    ret
branch19:
    stc
    ret
checkMono:
    mov      dx, offset again
    call     near ptr probeCrt
    jb       branch21
    mov      dl, 0bah
    in       al, dx
    and      al, 80h
    mov      ah, al
    mov      cx, 8000h
again46:
    in       al, dx
    and      al, 80h
    cmp      ah, al
    loope    again46
    jne      check5
    or       byte ptr _SwapMethod, 1
    jmp      short branch20
    nop
check5:
    or       byte ptr _SwapMethod, 2
branch20:
    stc
    ret
branch21:
    clc
    ret
probeCrt:
    mov      al, 0fh
    out      dx, al
    inc      dx
    in       al, dx
    mov      ah, al
    mov      al, 27h
    out      dx, al
    mov      cx, 222h
again47:
    nop
    loop     again47
    in       al, dx
    xchg     ah, al
    out      dx, al
    cmp      ah, 27h
    je       done27
    stc
done27:
    ret
SWAP_TEXT ends
    end
