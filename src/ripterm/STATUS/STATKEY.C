/* Status click. */

extern char LastCarrier;  /* Last carrier shared across routines */
extern char StatusFlag;  /* Status flag shared across routines */
extern int DefaultModem;  /* Default modem shared across routines */
extern int PrinterPort;  /* Printer port shared across routines */
extern long LogFile;  /* Log file shared across routines */
extern int PrintEcho;  /* Print echo shared across routines */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern char StatusTxtHoldDownRightMouse[];  /* Display text for StatusClick */
extern char StatusTxtHangupModem[];  /* Display text for StatusClick */
extern char StatusTxtNoModemHangup[];  /* Display text for StatusClick */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far setviewport();
extern int far YesNo();
extern int far Message();
extern int far AboutBox();
extern int far KeyMenuBar();
extern int far HangUp();
extern int far PhoneBook();
extern int far ShowHelp();
extern int far EditModem();
extern int far PauseLog();
extern int far TogglePrinter();

/* Local call target for BCC. The object joiner resolves PressStatus in its own module. */
int far PressStatus() { }

/* Determine the status click. Uses PressStatus and PhoneBook. */
int far StatusClick(int x, int y)
{
    int value, j;  /* Local copy of MaxY */
    int temp;
    int temp2;
    int temp3;

    if (!StatusVisible) {
        return 0;
    }
    temp = 2;
    value = MaxY;
    value += -11;
    temp2 = MaxX - 2;
    j = MaxY;
    j--;
    if (y < value || y > j || x < temp || x > temp2) {
        return 0;
    }
    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
            (ViewBottom = MaxY), 1);
    }
    if (x < 77) {
        PressStatus(temp, value, 76, j);
        ShowHelp(1);
    resume:;
    } else {
        if (x < 161) {
            PressStatus(79, value, 160, j);
            if (StatusFlag != 0) {
                Message(671, StatusTxtHoldDownRightMouse);
            } else {
                KeyMenuBar();
            }
        } else {
            if (x < 247) {
                PressStatus(163, value, 246, j);
                if (LogFile) {
                    PauseLog(0);
                    goto resume;
                }
                if (PrintEcho && PrinterPort >= 1) {
                    TogglePrinter();
                    return 1;
                }
                PressStatus(163, value, 246, j);
                ShowHelp(6);
                goto resume;
            }
            if (x < 365) {
                PressStatus(249, value, 364, j);
            } else {
                if (x >= 418) {
                    goto check;
                }
                PressStatus(367, value, 417, j);
            }
            EditModem();
            return 1;
        check:;
            if ((MaxX - 78) > x) {
                PressStatus(420, value, MaxX - 79, j);
                AboutBox();
            } else {
                PressStatus(MaxX - 76, value, temp2, j);
                if (LastCarrier != 0) {
                    if (DefaultModem) {
                        temp3 = YesNo(75, 40, StatusTxtHangupModem, 0, 349);
                        if (temp3 == 1) {
                            HangUp();
                        }
                    } else {
                        Message(-1, StatusTxtNoModemHangup);
                    }
                } else {
                    PhoneBook();
                }
            }
        }
    }
    return 1;
}
