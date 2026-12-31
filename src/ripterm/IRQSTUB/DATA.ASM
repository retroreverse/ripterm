; Interrupt entry and dispatch.

DGROUP group _DATA
_DATA segment word public 'DATA'
_DATA ends
    extrn    _IrqEntry:far
    extrn    _IrqEntry1:far
    extrn    _IrqEntry2:far
    extrn    _IrqEntry3:far
    extrn    _IrqEntry4:far
    extrn    _IrqEntry5:far
    extrn    _IrqEntry6:far
    extrn    _IrqEntry7:far
_DATA segment word public 'DATA'
    public   _IrqVector0
_IrqVector0 label byte
    dd       _IrqEntry
    public   _IrqVector1
_IrqVector1 label byte
    dd       _IrqEntry1
    public   _IrqVector2
_IrqVector2 label byte
    dd       _IrqEntry2
    public   _IrqVector3
_IrqVector3 label byte
    dd       _IrqEntry3
    public   _IrqVector4
_IrqVector4 label byte
    dd       _IrqEntry4
    public   _IrqVector5
_IrqVector5 label byte
    dd       _IrqEntry5
    public   _IrqVector6
_IrqVector6 label byte
    dd       _IrqEntry6
    public   _IrqVector7
_IrqVector7 label byte
    dd       _IrqEntry7
_DATA ends
    end
