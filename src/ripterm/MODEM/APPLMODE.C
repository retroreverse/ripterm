/* Apply modem. */

extern char far *ComPort;
extern char DefaultPort;
extern char DefaultParity;
extern char DefaultStops;
extern char DefaultBits;
extern long DefaultBaud;
extern int PortNumber;
extern int DefaultDuplex;
extern char DtrHangup;
extern char PortLocked;
extern char LeaveDtr;
extern char FullDuplex;
extern char UseModem;
extern char AddCrLf;
extern char FlowControl;
extern char UseModemBox;
extern char CrLfBox;
extern char FlowBox;
extern char LockBox;
extern char EchoBox;
extern char HangupBox;
extern char EditParity;
extern char EditStops;
extern char EditBits;
extern long EditBaud;
extern int EditPort;
extern int far Carrier();
extern int far DialDefaults();
extern int far SetPortMode();
extern int far ResetPortMode();
extern int far StartPort();

int far StoreModem() { }

void far ApplyModem(void)
{
    int portNo;

    portNo = EditPort;
    DefaultBaud = EditBaud;
    DefaultBits = EditBits;
    DefaultParity = EditParity;
    DefaultStops = EditStops;
    UseModem = UseModemBox;
    AddCrLf = CrLfBox;
    FlowControl = 0;
    if (FlowBox != 0) {
        FlowControl |= 2;
    }
    if (LockBox != 0) {
        PortLocked = 1;
    } else {
        PortLocked = 0;
    }
    DialDefaults();
    StoreModem();
    if (Carrier()) {
        if (LeaveDtr != 0) {
            goto doResetPortMode;
        }
        SetPortMode();
    } else {
        if (LeaveDtr != 0) {
        doResetPortMode:;
            ResetPortMode();
            ((int (far *)())(*(long far *)(ComPort + 50)))(ComPort, 0);
        }
    }
    ((int (far *)())(*(long far *)(ComPort + 30)))(ComPort);
    ComPort = (char far *)0L;
    PortNumber = (char)(DefaultPort = (*(char *)(char *)&portNo));
    DefaultDuplex = (char)(FullDuplex = (char)(!EchoBox));
    DtrHangup = HangupBox;
    StartPort();
}
