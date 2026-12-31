/* Apply modem. */

extern char far *ComPort;  /* Com port shared across routines */
extern char DefaultPort;  /* Default port shared across routines */
extern char DefaultParity;  /* Default parity shared across routines */
extern char DefaultStops;  /* Default stops shared across routines */
extern char DefaultBits;  /* Default bits shared across routines */
extern long DefaultBaud;  /* Default baud shared across routines */
extern int PortNumber;  /* Port number shared across routines */
extern int DefaultDuplex;  /* Default duplex shared across routines */
extern char DtrHangup;  /* DTR hangup shared across routines */
extern char PortLocked;  /* Port locked shared across routines */
extern char LeaveDtr;  /* Leave DTR shared across routines */
extern char FullDuplex;  /* Full duplex shared across routines */
extern char UseModem;  /* Use modem shared across routines */
extern char AddCrLf;  /* Add cr lf shared across routines */
extern char FlowControl;  /* Flow control shared across routines */
extern char UseModemBox;  /* Shared by ApplyModem and GetModem */
extern char CrLfBox;  /* Shared by ApplyModem and GetModem */
extern char FlowBox;  /* Shared by ApplyModem and GetModem */
extern char LockBox;  /* Shared by ApplyModem and GetModem */
extern char EchoBox;  /* Shared by ApplyModem and GetModem */
extern char HangupBox;  /* Shared by ApplyModem and GetModem */
extern char EditParity;  /* Edit parity shared across routines */
extern char EditStops;  /* Edit stops shared across routines */
extern char EditBits;  /* Edit bits shared across routines */
extern long EditBaud;  /* Edit baud shared across routines */
extern int EditPort;  /* Edit port shared across routines */
extern int far Carrier();
extern int far DialDefaults();
extern int far SetPortMode();
extern int far ResetPortMode();
extern int far StartPort();

/* Local call target for BCC. The object joiner resolves StoreModem in its own module. */
int far StoreModem() { }

/* Apply modem. Uses DialDefaults and StartPort. */
void far ApplyModem(void)
{
    int portNo;  /* Local copy of EditPort */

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
