; Auto transfer.

AUTORECV_TEXT segment byte public 'CODE'
AUTORECV_TEXT ends
DGROUP group _DATA
_DATA segment word public 'DATA'
    extrn    _TransferBuf:byte
    extrn    _TransferSeg:byte
    extrn    _ComPort:byte
    extrn    _ComPortSeg:byte
    extrn    _DataBits:byte
    extrn    _BaudRate:byte
    extrn    _BaudRateHi:byte
    extrn    _UploadDir:byte
    extrn    _HostBuffer:byte
    extrn    _TransferPending:byte
    extrn    _ReceivedList:byte
    extrn    _ReceivedTail:byte
    extrn    _ReceivedTailSeg:byte
    extrn    _XferFrame:byte
    extrn    _XferMode:byte
    extrn    _AutorecvTxtTransferBuffers:byte
    extrn    _WorkBuf:byte
    extrn    _WorkSeg:byte
    extrn    _Protocol:byte
    extrn    _XferWindow:byte
    extrn    _XferArea:byte
_DATA ends
    extrn    _delay:far
    extrn    _GetMemory:far
    extrn    _FileFrame:far
    extrn    _OpenStream:far
    extrn    _OpenDownload:far
    extrn    _Working:far
    extrn    _ReceiveName:far
    extrn    _SendName:far
    extrn    _CleanPath:far
    extrn    _RingBell:far
    extrn    _TestCarrier:far
    extrn    _SetFileOpen:far
    extrn    _ListDelete:far
    extrn    _ShowMouse:far
    extrn    _HideMouse:far
    extrn    _farfree:far
    extrn    _CloseWindow:far
    extrn    _OpenWindow:far
    extrn    _LowMemory:far
    extrn    _KermitReceive:far
    extrn    _KermitSend:far
    extrn    _YReceive:far
    extrn    _YSend:far
    extrn    _XReceive1K:far
    extrn    _XSend1K:far
    extrn    _XReceive:far
    extrn    _XSend:far
    extrn    _TransferError:far
    extrn    _ZmodemSend:far
    extrn    _ZmodemReceive:far
    extrn    _setmem:far
    extrn    _strcpy:far
    extrn    _strncpy:far
    extrn    _strupr:far
AUTORECV_TEXT segment byte public 'CODE'
    assume   cs:AUTORECV_TEXT, ds:DGROUP
    extrn    _ReceivedFile:near
    public   _AutoTransfer
; Handle a file transfer initiated by the remote system.
_AutoTransfer label near
    push     bp
    mov      bp, sp
    sub      sp, 0eh
    push     si
    push     di
    mov      di, word ptr [bp+8]
    mov      si, 32h
    mov      word ptr [bp-0eh], 87h
    les      bx, dword ptr _HostBuffer
    mov      byte ptr es:[bx], 0
    mov      al, 0
    push     ax
    mov      ax, 10h
    push     ax
    push     ds
    mov      ax, offset DGROUP:_ReceivedList
    push     ax
    call     far ptr _setmem              ; initialize the work area
    add      sp, 8
    mov      ax, word ptr [bp+0ch]
    or       ax, word ptr [bp+0eh]
    je       store
    push     word ptr [bp+0eh]
    push     word ptr [bp+0ch]
    call     far ptr _strupr
    pop      cx
    pop      cx
    mov      ax, word ptr [bp+0eh]
    mov      dx, word ptr [bp+0ch]
    mov      word ptr [bp-6], ax
    mov      word ptr [bp-8], dx
    jmp      short load
store:
    mov      word ptr [bp-6], 0
    mov      word ptr [bp-8], 0
load:
    mov      word ptr _Protocol, di
    cmp      word ptr [bp+6], 0
    jne      adjust
    cmp      di, 5
    jl       doOpenWindow
adjust:
    add      si, 14h
    sub      word ptr [bp-0eh], 0ah
doOpenWindow:
    mov      ax, 0dh
    push     ax
    mov      ax, 7
    push     ax
    push     ax
    push     si
    mov      ax, 175h
    push     ax
    push     word ptr [bp-0eh]
    mov      ax, 85h
    push     ax
    call     far ptr _OpenWindow          ; save the area behind the dialog
    add      sp, 0eh
    mov      word ptr [bp-2], dx
    mov      word ptr [bp-4], ax
    mov      word ptr _XferArea, dx
    mov      word ptr _XferWindow, ax
    or       ax, dx
    je       doGetMemory
    push     word ptr [bp-6]
    push     word ptr [bp-8]
    push     di
    push     word ptr [bp-2]
    push     word ptr [bp-4]
    call     far ptr _Working
    add      sp, 0ah
    call     far ptr _HideMouse
    cmp      word ptr [bp+6], 0
    jne      doFileFrame
    cmp      di, 5
    jl       doGetMemory
doFileFrame:
    mov      word ptr _XferFrame, 1
    push     word ptr [bp-2]
    push     word ptr [bp-4]
    call     far ptr _FileFrame
    pop      cx
    pop      cx
doGetMemory:
    mov      ax, 640h
    push     ax
    call     far ptr _GetMemory           ; reclaim scrollback before giving up
    pop      cx
    mov      word ptr [bp-0ah], dx
    mov      word ptr [bp-0ch], ax
    or       ax, dx
    jne      doFarfree
    push     ds
    mov      ax, offset DGROUP:_AutorecvTxtTransferBuffers
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    call     far ptr _LowMemory
    add      sp, 8
    push     word ptr _XferArea
    push     word ptr _XferWindow
    call     far ptr _CloseWindow         ; uncover the area underneath
    pop      cx
    pop      cx
    mov      word ptr _XferArea, 0
    mov      word ptr _XferWindow, 0
    call     far ptr _ShowMouse
    jmp      near ptr done
doFarfree:
    push     word ptr [bp-0ah]
    push     word ptr [bp-0ch]
    call     far ptr _farfree
    pop      cx
    pop      cx
    cmp      word ptr [bp+6], 0
    jne      doCleanPath
    mov      ax, seg _OpenDownload
    push     ax
    mov      ax, offset _OpenDownload
    push     ax
    call     far ptr _SetFileOpen
    pop      cx
    pop      cx
    push     word ptr [bp-6]
    push     word ptr [bp-8]
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    call     far ptr _strcpy
    add      sp, 8
    jmp      short clearReg
doCleanPath:
    push     ds
    mov      ax, offset DGROUP:_UploadDir
    push     ax
    push     word ptr _WorkSeg
    push     word ptr _WorkBuf
    push     word ptr [bp-6]
    push     word ptr [bp-8]
    call     far ptr _CleanPath
    add      sp, 0ch
    mov      al, 0
    push     ax
    mov      ax, 400h
    push     ax
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    call     far ptr _setmem
    add      sp, 8
    mov      ax, 3ffh
    push     ax
    push     word ptr _WorkSeg
    push     word ptr _WorkBuf
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    call     far ptr _strncpy             ; bound the copy to the field
    add      sp, 0ah
clearReg:
    xor      si, si
    cmp      word ptr _BaudRateHi, 0
    jl       doHideMouse
    jg       doDelay
    cmp      word ptr _BaudRate, 960h
    jbe      doHideMouse
doDelay:
    mov      ax, 1f4h
    push     ax
    call     far ptr _delay
    pop      cx
doHideMouse:
    call     far ptr _HideMouse
    cmp      word ptr [bp+6], 0
    jne      doTestCarrier
    jmp      near ptr doTestCarrier2
doTestCarrier:
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _TestCarrier
    pop      cx
    pop      cx
    cmp      ax, 80h
    je       load2
    jmp      near ptr load3
load2:
    mov      bx, di
    dec      bx
    cmp      bx, 7
    jbe      shift
    jmp      near ptr doShowMouse
shift:
    shl      bx, 1
    jmp      word ptr cs:jumpTable4[bx]   ; dispatch the selected case
again:
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 3f0h
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XSend
    add      sp, 1ah
    mov      si, ax
    or       ax, ax
    jl       nextRingBell
    jmp      near ptr doShowMouse
nextRingBell:
    call     far ptr _RingBell
    xor      ax, ax
nextTransferError:
    push     ax
    push     si
    call     far ptr _TransferError
    pop      cx
    pop      cx
    jmp      near ptr doShowMouse
again2:
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XSend
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch
    jmp      near ptr doShowMouse
dispatch:
    jmp      short nextRingBell
again3:
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XSend1K
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch2
    jmp      near ptr doShowMouse
dispatch2:
    jmp      near ptr nextRingBell
again4:
    xor      ax, ax
    push     ax
    mov      ax, 3f3h
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XSend1K
    add      sp, 1ah
    mov      si, ax
    or       ax, ax
    jl       dispatch3
    jmp      near ptr doShowMouse
dispatch3:
    jmp      near ptr nextRingBell
again5:
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _YSend
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch4
    jmp      near ptr doShowMouse
dispatch4:
    jmp      near ptr nextRingBell
again6:
    xor      ax, ax
    push     ax
    mov      ax, 3f3h
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _YSend
    add      sp, 1ah
    mov      si, ax
    or       ax, ax
    jl       dispatch5
    jmp      near ptr doShowMouse
dispatch5:
    jmp      near ptr nextRingBell
again7:
    mov      word ptr _XferMode, 1
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _ZmodemSend
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       doRingBell
    jmp      near ptr load6
doRingBell:
    call     far ptr _RingBell
    xor      ax, ax
    jmp      near ptr doTransferError
    jmp      near ptr load6
again8:
    cmp      word ptr _DataBits, 7
    jne      clearReg2
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 3eah
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _KermitSend
    add      sp, 1ah
    mov      si, ax
    or       ax, ax
    jl       dispatch6
    jmp      near ptr doShowMouse
dispatch6:
    jmp      near ptr nextRingBell
clearReg2:
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _KermitSend
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch7
    jmp      near ptr doShowMouse
dispatch7:
    jmp      near ptr nextRingBell
load3:
    mov      bx, di
    dec      bx
    cmp      bx, 7
    jbe      shift2
    jmp      near ptr doShowMouse
shift2:
    shl      bx, 1
    jmp      word ptr cs:jumpTable3[bx]   ; dispatch the selected case
again9:
    xor      ax, ax
    push     ax
    mov      ax, 3f0h
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XSend
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch8
    jmp      near ptr doShowMouse
dispatch8:
    jmp      near ptr nextRingBell
again10:
    xor      ax, ax
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XSend
    add      sp, 16h
    mov      si, ax
    or       ax, ax
    jl       dispatch9
    jmp      near ptr doShowMouse
dispatch9:
    jmp      near ptr nextRingBell
again11:
    xor      ax, ax
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XSend1K
    add      sp, 16h
    mov      si, ax
    or       ax, ax
    jl       dispatch10
    jmp      near ptr doShowMouse
dispatch10:
    jmp      near ptr nextRingBell
again12:
    xor      ax, ax
    push     ax
    mov      ax, 3f3h
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XSend1K
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch11
    jmp      near ptr doShowMouse
dispatch11:
    jmp      near ptr nextRingBell
again13:
    xor      ax, ax
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _YSend
    add      sp, 16h
    mov      si, ax
    or       ax, ax
    jl       dispatch12
    jmp      near ptr doShowMouse
dispatch12:
    jmp      near ptr nextRingBell
again14:
    xor      ax, ax
    push     ax
    mov      ax, 3f3h
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _YSend
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch13
    jmp      near ptr doShowMouse
dispatch13:
    jmp      near ptr nextRingBell
again15:
    mov      word ptr _XferMode, 1
    xor      ax, ax
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _ZmodemSend
    add      sp, 16h
    mov      si, ax
    or       ax, ax
    jl       doRingBell2
    jmp      near ptr load6
doRingBell2:
    call     far ptr _RingBell
    xor      ax, ax
    push     ax
    push     si
    call     far ptr _TransferError
    pop      cx
    pop      cx
    jmp      near ptr load6
    jmp      near ptr load6
again16:
    cmp      word ptr _DataBits, 7
    jne      clearReg3
    xor      ax, ax
    push     ax
    mov      ax, 3eah
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _KermitSend
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch14
    jmp      near ptr doShowMouse
dispatch14:
    jmp      near ptr nextRingBell
clearReg3:
    xor      ax, ax
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _SendName
    push     ax
    mov      ax, offset _SendName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _KermitSend
    add      sp, 16h
    mov      si, ax
    or       ax, ax
    jl       dispatch15
    jmp      near ptr doShowMouse
dispatch15:
    jmp      near ptr nextRingBell
doTestCarrier2:
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _TestCarrier
    pop      cx
    pop      cx
    cmp      ax, 80h
    je       load4
    jmp      near ptr load5
load4:
    mov      bx, di
    cmp      bx, 7
    jbe      shift3
    jmp      near ptr doShowMouse
shift3:
    shl      bx, 1
    jmp      word ptr cs:jumpTable2[bx]   ; dispatch the selected case
again17:
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 3f0h
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XReceive
    add      sp, 1ah
    mov      si, ax
    or       ax, ax
    jl       dispatch16
    jmp      near ptr doShowMouse
dispatch16:
    jmp      near ptr doRingBell4
again18:
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XReceive
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch17
    jmp      near ptr doShowMouse
dispatch17:
    jmp      near ptr doRingBell4
again19:
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XReceive1K
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch18
    jmp      near ptr doShowMouse
dispatch18:
    jmp      near ptr doRingBell4
again20:
    xor      ax, ax
    push     ax
    mov      ax, 3f3h
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XReceive1K
    add      sp, 1ah
    mov      si, ax
    or       ax, ax
    jl       dispatch19
    jmp      near ptr doShowMouse
dispatch19:
    jmp      near ptr doRingBell4
again21:
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _KermitReceive
    add      sp, 14h
    mov      si, ax
    or       ax, ax
    jl       dispatch20
    jmp      near ptr doShowMouse
dispatch20:
    jmp      near ptr doRingBell4
again22:
    xor      ax, ax
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _YReceive
    add      sp, 14h
    mov      si, ax
    or       ax, ax
    jl       dispatch21
    jmp      near ptr doShowMouse
dispatch21:
    jmp      near ptr doRingBell4
again23:
    xor      ax, ax
    push     ax
    mov      ax, 3f3h
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _YReceive
    add      sp, 16h
    mov      si, ax
    or       ax, ax
    jl       dispatch22
    jmp      near ptr doShowMouse
dispatch22:
    jmp      near ptr doRingBell4
again24:
    mov      word ptr _XferMode, 1
    xor      ax, ax
    push     ax
    mov      ax, 3f5h
    push     ax
    mov      ax, 3f6h
    push     ax
    mov      ax, 3eeh
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _ZmodemReceive
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       doRingBell3
    jmp      near ptr load6
doRingBell3:
    call     far ptr _RingBell
    mov      ax, 1
    push     ax
    push     si
    call     far ptr _TransferError
    pop      cx
    pop      cx
    jmp      near ptr load6
    jmp      near ptr load6
load5:
    mov      bx, di
    cmp      bx, 7
    jbe      shift4
    jmp      near ptr doShowMouse
shift4:
    shl      bx, 1
    jmp      word ptr cs:jumpTable[bx]    ; dispatch the selected case
again25:
    xor      ax, ax
    push     ax
    mov      ax, 3f0h
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XReceive
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch23
    jmp      near ptr doShowMouse
dispatch23:
    jmp      near ptr doRingBell4
again26:
    xor      ax, ax
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XReceive
    add      sp, 16h
    mov      si, ax
    or       ax, ax
    jl       dispatch24
    jmp      near ptr doShowMouse
dispatch24:
    jmp      near ptr doRingBell4
again27:
    xor      ax, ax
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XReceive1K
    add      sp, 16h
    mov      si, ax
    or       ax, ax
    jl       dispatch25
    jmp      near ptr doShowMouse
dispatch25:
    jmp      near ptr doRingBell4
again28:
    xor      ax, ax
    push     ax
    mov      ax, 3f3h
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _TransferSeg
    push     word ptr _TransferBuf
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _XReceive1K
    add      sp, 18h
    mov      si, ax
    or       ax, ax
    jl       dispatch26
    jmp      near ptr doShowMouse
dispatch26:
    jmp      near ptr doRingBell4
again29:
    xor      ax, ax
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _KermitReceive
    add      sp, 12h
    mov      si, ax
    or       ax, ax
    jl       dispatch27
    jmp      near ptr doShowMouse
dispatch27:
    jmp      short doRingBell4
again30:
    xor      ax, ax
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _YReceive
    add      sp, 12h
    mov      si, ax
    or       ax, ax
    jl       dispatch28
    jmp      near ptr doShowMouse
dispatch28:
    jmp      short doRingBell4
again31:
    xor      ax, ax
    push     ax
    mov      ax, 3f3h
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _YReceive
    add      sp, 14h
    mov      si, ax
    or       ax, ax
    jge      doShowMouse
doRingBell4:
    call     far ptr _RingBell
    mov      ax, 1
    jmp      near ptr nextTransferError
again32:
    mov      word ptr _XferMode, 1
    xor      ax, ax
    push     ax
    mov      ax, 3f5h
    push     ax
    mov      ax, 3f6h
    push     ax
    mov      ax, 1bh
    push     ax
    mov      ax, 3efh
    push     ax
    mov      ax, seg _ReceiveName
    push     ax
    mov      ax, offset _ReceiveName
    push     ax
    xor      ax, ax
    xor      dx, dx
    push     ax
    push     dx
    push     word ptr _ComPortSeg
    push     word ptr _ComPort
    call     far ptr _ZmodemReceive
    add      sp, 16h
    mov      si, ax
    or       ax, ax
    jge      load6
    call     far ptr _RingBell
    mov      ax, 1
doTransferError:
    push     ax
    push     si
    call     far ptr _TransferError
    pop      cx
    pop      cx
load6:
    mov      byte ptr _TransferPending, 1
doShowMouse:
    call     far ptr _ShowMouse           ; return the pointer to the caller
    or       si, si
    jge      doSetFileOpen
    mov      ax, word ptr _ReceivedTail
    or       ax, word ptr _ReceivedTailSeg
    je       doSetFileOpen
    mov      ax, 1
    push     ax
    push     word ptr _ReceivedTailSeg
    push     word ptr _ReceivedTail
    push     ds
    mov      ax, offset DGROUP:_ReceivedList
    push     ax
    call     far ptr _ListDelete
    add      sp, 0ah
doSetFileOpen:
    mov      word ptr _XferFrame, 0
    mov      ax, seg _OpenStream
    push     ax
    mov      ax, offset _OpenStream
    push     ax
    call     far ptr _SetFileOpen
    pop      cx
    pop      cx
    mov      ax, word ptr [bp-4]
    or       ax, word ptr [bp-2]
    je       doReceivedFile
    push     word ptr [bp-2]
    push     word ptr [bp-4]
    call     far ptr _CloseWindow
    pop      cx
    pop      cx
doReceivedFile:
    push     word ptr [bp+0ah]
    push     cs
    call     _ReceivedFile
    pop      cx
done:
    pop      di
    pop      si
    mov      sp, bp
    pop      bp
    retf
jumpTable label word                      ; dispatch table
    dw       again25
    dw       again26
    dw       again27
    dw       again28
    dw       again29
    dw       again30
    dw       again31
    dw       again32
jumpTable2 label word  ; Branch targets for dispatch table 2
    dw       again17
    dw       again18
    dw       again19
    dw       again20
    dw       again21
    dw       again22
    dw       again23
    dw       again24
jumpTable3 label word  ; Branch targets for dispatch table 3
    dw       again9
    dw       again10
    dw       again11
    dw       again12
    dw       again13
    dw       again14
    dw       again15
    dw       again16
jumpTable4 label word  ; Branch targets for dispatch table 4
    dw       again
    dw       again2
    dw       again3
    dw       again4
    dw       again5
    dw       again6
    dw       again7
    dw       again8
AUTORECV_TEXT ends
    end
