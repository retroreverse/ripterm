/* Port address. */

extern char far *ComPort;
extern int PortNumber;
extern char PhoneDetail[];
extern char LeaveDtr;
extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern char PorteditFmtX[];
extern char PorteditTxtEnterSerialPortIO[];
extern char PorteditTxtIllegalAddressVal[];
extern int MaxY;
extern int MaxX;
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

void far PortAddress(void)
{
    int value;
    char buf[6];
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
