/* Set up the controls for the modem dialog. */

#include <dos.h>

extern char DefaultPort;  /* Default port shared across routines */
extern char DefaultParity;  /* Default parity shared across routines */
extern char DefaultStops;  /* Default stops shared across routines */
extern char DefaultBits;  /* Default bits shared across routines */
extern unsigned DefaultBaud, DefaultBaudHi;  /* Used together in GetModem */
extern int DefaultDuplex;  /* Default duplex shared across routines */
extern char DtrHangup;  /* DTR hangup shared across routines */
extern char PortLocked;  /* Port locked shared across routines */
extern unsigned HostBuffer, HostBufSeg;  /* Used together in CopyEntries */
extern char ModemInit[];  /* Modem initialize shared across routines */
extern char ModemAnswer[];  /* Modem answer shared across routines */
extern char ResetString[];  /* Reset string shared across routines */
extern char DialTime[];  /* Dial time shared across routines */
extern char UseModem;  /* Use modem shared across routines */
extern char AddCrLf;  /* Add cr lf shared across routines */
extern char FlowControl;  /* Flow control shared across routines */
extern char PhoneEdValue[], SavePending[];  /* Used together in GetModem */
extern long MenuLabel274Ptr;  /* Menu label274 pointer shared across routines */
extern long MenuLabel275Ptr;  /* Shared by GetModem and GetEntry */
extern long MenuLabel276Ptr;  /* Shared by GetModem and GetEntry */
extern long MenuLabel277Ptr;  /* Shared by GetModem and GetEntry */
extern long MenuLabel278Ptr;  /* Shared by GetModem and GetEntry */
extern long MenuLabel279Ptr;  /* Shared by GetModem and GetEntry */
extern long MenuLabel280Ptr;  /* Shared by GetModem and GetEntry */
extern long MenuLabel281Ptr;  /* Shared by GetModem and GetEntry */
extern long MenuLabel282Ptr;  /* Shared by GetModem and GetEntry */
extern long MenuLabel292Ptr;  /* Menu label292 pointer shared across routines */
extern long MenuLabel293Ptr;  /* Shared by GetModem and GetEntry */
extern long MenuLabel296Ptr[];  /* Menu label296 pointer shared across routines */
extern long MenuLabel264Ptr2;  /* Menu label264 pointer 2 shared across routines */
extern long MenuLabel265Ptr2;  /* Shared by GetModem and GetEntry */
extern char GetModemCtrl[];  /* Referenced by GetModem */
extern long ModemLabel10Ptr;  /* Referenced by GetModem */
extern long ModemLabel11Ptr;  /* Referenced by GetModem */
extern long ModemLabel12Ptr;  /* Referenced by GetModem */
extern long ModemLabel13Ptr;  /* Referenced by GetModem */
extern long ModemLabel10Ptr2;  /* Referenced by GetModem */
extern char UseModemBox;  /* Shared by ApplyModem and GetModem */
extern char CrLfBox;  /* Shared by ApplyModem and GetModem */
extern char FlowBox;  /* Shared by ApplyModem and GetModem */
extern char LockBox;  /* Shared by ApplyModem and GetModem */
extern char EchoBox;  /* Shared by ApplyModem and GetModem */
extern char HangupBox;  /* Shared by ApplyModem and GetModem */
extern char EditParity;  /* Edit parity shared across routines */
extern char EditStops;  /* Edit stops shared across routines */
extern char EditBits;  /* Edit bits shared across routines */
extern unsigned EditBaud;  /* Edit baud shared across routines */
extern int EditBaudHi;  /* Shared by EditModem and GetModem */
extern int EditPort;  /* Edit port shared across routines */
extern int far strcpy();

/* Local call target for BCC. The object joiner resolves LoadModem in its own module. */
int far LoadModem() {}

/* Set up the controls for the modem dialog. Calls LoadModem. */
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
