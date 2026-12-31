/* Set up the controls for the modem dialog. */

#include <dos.h>

extern char DefaultPort;
extern char DefaultParity;
extern char DefaultStops;
extern char DefaultBits;
extern unsigned DefaultBaud, DefaultBaudHi;
extern int DefaultDuplex;
extern char DtrHangup;
extern char PortLocked;
extern unsigned HostBuffer, HostBufSeg;
extern char ModemInit[];
extern char ModemAnswer[];
extern char ResetString[];
extern char DialTime[];
extern char UseModem;
extern char AddCrLf;
extern char FlowControl;
extern char PhoneEdValue[], SavePending[];
extern long MenuLabel274Ptr;
extern long MenuLabel275Ptr;
extern long MenuLabel276Ptr;
extern long MenuLabel277Ptr;
extern long MenuLabel278Ptr;
extern long MenuLabel279Ptr;
extern long MenuLabel280Ptr;
extern long MenuLabel281Ptr;
extern long MenuLabel282Ptr;
extern long MenuLabel292Ptr;
extern long MenuLabel293Ptr;
extern long MenuLabel296Ptr[];
extern long MenuLabel264Ptr2;
extern long MenuLabel265Ptr2;
extern char GetModemCtrl[];
extern long ModemLabel10Ptr;
extern long ModemLabel11Ptr;
extern long ModemLabel12Ptr;
extern long ModemLabel13Ptr;
extern long ModemLabel10Ptr2;
extern char UseModemBox;
extern char CrLfBox;
extern char FlowBox;
extern char LockBox;
extern char EchoBox;
extern char HangupBox;
extern char EditParity;
extern char EditStops;
extern char EditBits;
extern unsigned EditBaud;
extern int EditBaudHi;
extern int EditPort;
extern int far strcpy();

int far LoadModem() {}

void far GetModem(void)
{
    int i;

    LoadModem();
    i = 0;
    do {
        GetModemCtrl[i * 56] = 0;
        i++;
    } while (i < 29);
    strcpy(HostBuffer, HostBufSeg, ModemInit);
    strcpy((char far *)MK_FP(HostBufSeg, HostBuffer) + 45, ModemAnswer);
    strcpy((char far *)MK_FP(HostBufSeg, HostBuffer) + 90, ResetString);
    strcpy((char far *)MK_FP(HostBufSeg, HostBuffer) + 135, DialTime);
    EditPort = DefaultPort;
    _AX = DefaultBaudHi;
    _DX = DefaultBaud;
    EditBaudHi = _AX;
    EditBaud = _DX;
    EditBits = DefaultBits;
    EditParity = DefaultParity;
    EditStops = DefaultStops;
    _BX = EditPort << 2;
    ModemLabel10Ptr = (long)MK_FP(*(unsigned *)&SavePending[_BX],
                                  *(unsigned *)&PhoneEdValue[_BX]);
    switch ((long)MK_FP(EditBaudHi, EditBaud)) {
    case 300L:
        ModemLabel11Ptr = MenuLabel274Ptr;
        break;
    case 1200L:
        ModemLabel11Ptr = MenuLabel275Ptr;
        break;
    case 2400L:
        ModemLabel11Ptr = MenuLabel276Ptr;
        break;
    case 4800L:
        ModemLabel11Ptr = MenuLabel277Ptr;
        break;
    case 9600L:
        ModemLabel11Ptr = MenuLabel278Ptr;
        break;
    case 19200L:
        ModemLabel11Ptr = MenuLabel279Ptr;
        break;
    case 38400L:
        ModemLabel11Ptr = MenuLabel280Ptr;
        break;
    case 57600L:
        ModemLabel11Ptr = MenuLabel281Ptr;
        break;
    case 115200L:
        ModemLabel11Ptr = MenuLabel282Ptr;
        break;
    }
    switch (EditBits) {
    case 8:
        ModemLabel12Ptr = MenuLabel292Ptr;
        break;
    case 7:
        ModemLabel12Ptr = MenuLabel293Ptr;
        break;
    }
    ModemLabel13Ptr = MenuLabel296Ptr[EditParity];
    switch (EditStops) {
    case 1:
        ModemLabel10Ptr2 = MenuLabel264Ptr2;
        break;
    case 2:
        ModemLabel10Ptr2 = MenuLabel265Ptr2;
        break;
    }
    UseModemBox = UseModem;
    CrLfBox = AddCrLf;
    FlowBox = ((FlowControl & 2) != 0 ? 1 : 0);
    LockBox = (PortLocked != 0 ? 1 : 0);
    EchoBox = (char)(!DefaultDuplex);
    HangupBox = DtrHangup;
}
