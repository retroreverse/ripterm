/* Status click. */

extern char LastCarrier;
extern char StatusFlag;
extern int DefaultModem;
extern int PrinterPort;
extern long LogFile;
extern int PrintEcho;
extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern int StatusVisible;
extern char StatusTxtHoldDownRightMouse[];
extern char StatusTxtHangupModem[];
extern char StatusTxtNoModemHangup[];
extern int MaxY;
extern int MaxX;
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

int far PressStatus() { }

int far StatusClick(int x, int y)
{
    int value, j;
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
