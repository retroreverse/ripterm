/* Port address. */

extern char far *ComPort;  /* Com port shared across routines */
extern int PortNumber;  /* Port number shared across routines */
extern char PhoneDetail[];  /* Phone detail shared across routines */
extern char LeaveDtr;  /* Leave DTR shared across routines */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern char PorteditFmtX[];  /* Format template for PortAddress */
extern char PorteditTxtEnterSerialPortIO[];  /* Display text for PortAddress */
extern char PorteditTxtIllegalAddressVal[];  /* Display text for PortAddress */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far setviewport();
extern int far sprintf();
extern int far strtol();
extern int far strupr();
extern int far Carrier();
extern int far TrimRight();
extern int far TrimLeft();
extern int far Message();
extern int far Prompt();
extern int far SetPortMode();
extern int far ResetPortMode();
extern int far StartPort();

/* Handle port address. Uses Prompt and StartPort. */
void far PortAddress(void)
{
    int value;  /* Result from strtol */
    char buf[6];  /* Passed to sprintf */
    int temp;

    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
            (ViewBottom = MaxY), 1);
    }
    temp = (*(int *)&PhoneDetail[PortNumber << 1]);
    sprintf(buf, PorteditFmtX, temp);
    for (;;) {
        if (!(Prompt(50, 40, buf, 4, PorteditTxtEnterSerialPortIO, 545))) {
            return;
        }
        TrimRight(buf);
        TrimLeft(buf);
        strupr(buf);
        value = strtol(buf, 0L, 16);
        if (((unsigned)value) > 0) {
            break;
        }
        Message(-1, PorteditTxtIllegalAddressVal);
    }
    if (Carrier()) {
        if (LeaveDtr != 0) {
            ResetPortMode();
        } else {
            SetPortMode();
        }
    }
    ((int (far *)())(*(long far *)(ComPort + 30)))(ComPort);
    (*(int *)&PhoneDetail[PortNumber << 1]) = value;
    StartPort();
}
