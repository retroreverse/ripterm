; Mouse and dialog defaults.

DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
    extrn    _malloc:far
_DATA segment word public 'DATA'
    public   _WorkBuf
_WorkBuf label byte  ; Offset of the shared work buffer
    dw       0
    public   _WorkSeg
_WorkSeg label byte  ; Segment of the shared work buffer
    dw       0
    public   _MouseVisible
_MouseVisible label byte  ; Current pointer visibility
    dw       0
    public   _MouseEnabled
_MouseEnabled label byte  ; Enable mouse input
    dw       1
    public   _PaneSize
_PaneSize label byte  ; Low word of the pane size
    dw       0
    public   _PaneSizeHi
_PaneSizeHi label byte  ; High word of the pane size
    dw       0
    public   _ButtonState
_ButtonState label byte  ; Button state
    dw       0
    public   _HelpHook
_HelpHook label byte  ; Optional help callback
    dw       0, 0
    public   _AllocHook
_AllocHook label byte  ; Allocation callback, initially malloc
    dd       _malloc
    public   _ButtonCleanup
_ButtonCleanup label byte  ; Button cleanup callback
    dw       0
    public   _ButtonImage
_ButtonImage label byte  ; Button image
    dw       0, 0, 0
    public   _ZoomEnabled
_ZoomEnabled label byte  ; Zoom enabled
    dw       1
    public   _DriverCursor
_DriverCursor label byte  ; Driver cursor
    dw       0
    public   _MouseInstalled
_MouseInstalled label byte  ; Mouse installed
    dw       1
_DATA ends
_CONST segment word public 'CONST'
    public   _IrqTable
_IrqTable label byte  ; Interrupt dispatch records
    dw       0
    public   _RemoveIrqValue
_RemoveIrqValue label byte  ; Remove IRQ value
    dw       0, 0, 0, 0, 0, 0, 0
    public   _RemoveIrqValue2
_RemoveIrqValue2 label byte  ; Remove IRQ value 2
    dw       0, 0, 0, 0
    public   _RemoveIrqValue3
_RemoveIrqValue3 label byte  ; Remove IRQ value 3
    dw       0, 0
    public   _IrqVector
_IrqVector label byte  ; IRQ vector
    dw       0
    public   _RemoveIrqValue4
_RemoveIrqValue4 label byte  ; Remove IRQ value 4
    dw       0
    public   _RemoveIrqValue5
_RemoveIrqValue5 label byte  ; Remove IRQ value 5
    dw       0
    public   _RemoveIrqValue6
_RemoveIrqValue6 label byte  ; Remove IRQ value 6
    dw       0
    public   _RemoveIrqValue7
_RemoveIrqValue7 label byte  ; Remove IRQ value 7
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
