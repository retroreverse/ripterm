; Mouse and dialog defaults.

DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
    extrn    _malloc:far
_DATA segment word public 'DATA'
    public   _WorkBuf
_WorkBuf label byte
    dw       0
    public   _WorkSeg
_WorkSeg label byte
    dw       0
    public   _MouseVisible
_MouseVisible label byte
    dw       0
    public   _MouseEnabled
_MouseEnabled label byte
    dw       1
    public   _PaneSize
_PaneSize label byte
    dw       0
    public   _PaneSizeHi
_PaneSizeHi label byte
    dw       0
    public   _ButtonState
_ButtonState label byte
    dw       0
    public   _HelpHook
_HelpHook label byte
    dw       0, 0
    public   _AllocHook
_AllocHook label byte
    dd       _malloc
    public   _ButtonCleanup
_ButtonCleanup label byte
    dw       0
    public   _ButtonImage
_ButtonImage label byte
    dw       0, 0, 0
    public   _ZoomEnabled
_ZoomEnabled label byte
    dw       1
    public   _DriverCursor
_DriverCursor label byte
    dw       0
    public   _MouseInstalled
_MouseInstalled label byte
    dw       1
_DATA ends
_CONST segment word public 'CONST'
    public   _IrqTable
_IrqTable label byte
    dw       0
    public   _RemoveIrqValue
_RemoveIrqValue label byte
    dw       0, 0, 0, 0, 0, 0, 0
    public   _RemoveIrqValue2
_RemoveIrqValue2 label byte
    dw       0, 0, 0, 0
    public   _RemoveIrqValue3
_RemoveIrqValue3 label byte
    dw       0, 0
    public   _IrqVector
_IrqVector label byte
    dw       0
    public   _RemoveIrqValue4
_RemoveIrqValue4 label byte
    dw       0
    public   _RemoveIrqValue5
_RemoveIrqValue5 label byte
    dw       0
    public   _RemoveIrqValue6
_RemoveIrqValue6 label byte
    dw       0
    public   _RemoveIrqValue7
_RemoveIrqValue7 label byte
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0, 0, 0
    dw       0, 0, 0, 0, 0, 0
_CONST ends
    end
