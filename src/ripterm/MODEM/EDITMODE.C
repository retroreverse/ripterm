/* Edit the modem settings and apply or save the changes. */

#include <dos.h>
extern unsigned HostBuffer, HostBufSeg;  /* Used together in CopyEntries */
extern char ModemInit[];  /* Modem initialize shared across routines */
extern char ModemAnswer[];  /* Modem answer shared across routines */
extern char ResetString[];  /* Reset string shared across routines */
extern char DialTime[];  /* Dial time shared across routines */
extern char MenuLabel264Ptr[];  /* Shared by EditModem and EditEntry */
extern char TermCom1Ptr[];  /* Shared by EditModem and EditEntry */
extern char MenuLabel274Ptr[];  /* Menu label274 pointer shared across routines */
extern char Term300BaudPtr[];  /* Shared by EditModem and EditEntry */
extern char MenuLabel292Ptr[];  /* Menu label292 pointer shared across routines */
extern char Term8BitsPtr[];  /* Shared by EditModem and EditEntry */
extern char MenuLabel296Ptr[];  /* Menu label296 pointer shared across routines */
extern char TermNoParityPtr[];  /* Shared by EditModem and EditEntry */
extern char MenuLabel264Ptr2[];  /* Menu label264 pointer 2 shared across routines */
extern char Term1BitPtr[];  /* Shared by EditModem and EditEntry */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern char EditModemCtrl[];  /* Referenced by EditModem */
extern char ModemLabel1Ptr[];  /* Referenced by EditModem */
extern char ModemTxtModemSettingsDialo[];  /* Display text for EditModem */
extern char ModemTxtModemSettings[];  /* Display text for EditModem */
extern char ModemTxtComPorts[];  /* Display text for EditModem */
extern char ModemTxtBaudRates[];  /* Display text for EditModem */
extern char ModemTxtDataBits2[];  /* Display text for EditModem */
extern char ModemTxtParity2[];  /* Display text for EditModem */
extern char ModemTxtStopBits2[];  /* Display text for EditModem */
extern unsigned PaneSize, PaneSizeHi;  /* Used together in EditApp */
extern char EditParity;  /* Edit parity shared across routines */
extern char EditStops;  /* Edit stops shared across routines */
extern char EditBits;  /* Edit bits shared across routines */
extern unsigned EditBaud;  /* Edit baud shared across routines */
extern int EditBaudHi;  /* Shared by EditModem and GetModem */
extern int EditPort;  /* Edit port shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far bioskey();
extern int far line();
extern int far outtextxy();
extern int far setcolor();
extern int far settextjustify();
extern int far settextstyle();
extern int far setviewport();
extern int far strcpy();
extern int far textwidth();
extern int far DrawStatus();
extern int far RaisedBox();
extern int far KeyClick();
extern int far GetMouse();
extern int far ShowMouse();
extern int far HideMouse();
extern int far Choose();
extern int far CloseWindow();
extern long far OpenWindow();
extern int far DoDialog();
extern int far ButtonRect();
extern int far ShowButton();
extern int far ShowButtons();
extern int far LowMemory();
extern int far WriteSetup();
extern int far ShowHelp();

/* Local call target for BCC. The object joiner resolves GetModem in its own module. */
int far GetModem() {}
/* Local call target for BCC. The object joiner resolves ApplyModem in its own module. */
int far ApplyModem() {}

/* Edit the modem settings and apply or save the changes. Uses GetModem and WriteSetup. */
void far EditModem(void)
{
    int key, scan, button;  /* Result from textwidth, Dispatch selector, Result from DoDialog */
    char far *window;  /* Result from OpenWindow */
    int x;
    int y;
    int status;  /* Local copy of StatusVisible */
    int shift;  /* Result from bioskey */
    int save;  /* Save */
    int choice;  /* Result from Choose */
    long title;  /* Title */

    save = 0;
    status = StatusVisible;
    GetModem();
    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
                    (ViewBottom = MaxY), 1);
    }
    if (!(window = (char far *)OpenWindow(52, 25, 535, 267, 7, 7, 13))) {
        LowMemory(PaneSize, PaneSizeHi, ModemTxtModemSettingsDialo);
    } else {
        HideMouse();
        key = textwidth((title = ModemTxtModemSettings));
        settextstyle(0, 0, 1);
        settextjustify(0, 2);
        setcolor(0);
        outtextxy((*(int far *)window) + ((535 - key) / 2),
                  (*(int far *)(window + 2)) + 12, title);
        setcolor(14);
        outtextxy(((*(int far *)window) + ((535 - key) / 2)) - 1,
                  (*(int far *)(window + 2)) + 11, title);
        RaisedBox((*(int far *)window) + 10, (*(int far *)(window + 2)) + 8,
                  ((*(int far *)window) + (*(int far *)(window + 4))) - 10,
                  ((*(int far *)(window + 2)) + (*(int far *)(window + 6))) -
                      9);
        setcolor(8);
        line(63, 47, 576, 47);
        setcolor(15);
        line(63, 48, 576, 48);
        ShowButtons(window, 29, EditModemCtrl);
        setcolor(0);
        ShowMouse();
        while (!((GetMouse((char far *)&x, (char far *)&y)) & 1)) {
            key = bioskey(1);
            shift = bioskey(2);
            scan = key;
            scan >>= 8;
            scan &= 255;
            key &= 255;
            if (key == 27) {
                bioskey(0);
                strcpy(ModemInit, HostBuffer, HostBufSeg);
                strcpy(ModemAnswer,
                       ((char far *)MK_FP(HostBufSeg, HostBuffer)) + 45);
                strcpy(ResetString,
                       ((char far *)MK_FP(HostBufSeg, HostBuffer)) + 90);
                strcpy(DialTime,
                       ((char far *)MK_FP(HostBufSeg, HostBuffer)) + 135);
                goto done;
            }
            if ((!key && scan) || (scan && shift & 8)) {
                switch (scan) {
                case 24:
                case 28:
                    bioskey(0);
                    button = 0;
                    break;
                case 38:
                    bioskey(0);
                    button = 1;
                    break;
                case 47:
                    bioskey(0);
                    button = 2;
                    break;
                case 35:
                case 59:
                    bioskey(0);
                    button = 3;
                    break;
                case 23:
                    bioskey(0);
                    button = 5;
                    break;
                case 17:
                    bioskey(0);
                    button = 6;
                    break;
                case 18:
                    bioskey(0);
                    button = 7;
                    break;
                case 20:
                    bioskey(0);
                    button = 8;
                    break;
                case 46:
                    bioskey(0);
                    button = 13;
                    break;
                case 48:
                    bioskey(0);
                    button = 14;
                    break;
                case 32:
                    bioskey(0);
                    button = 15;
                    break;
                case 25:
                    bioskey(0);
                    button = 16;
                    break;
                case 31:
                    bioskey(0);
                    button = 17;
                    break;
                case 22:
                    bioskey(0);
                    button = 23;
                    break;
                case 33:
                    bioskey(0);
                    button = 24;
                    break;
                case 19:
                    bioskey(0);
                    button = 25;
                    break;
                case 37:
                    bioskey(0);
                    button = 26;
                    break;
                case 30:
                    bioskey(0);
                    button = 27;
                    break;
                case 34:
                    bioskey(0);
                    button = 28;
                    break;
                default:
                    if (key) {
                        goto dialog;
                    }
                    bioskey(0);
                    KeyClick();
                    continue;
                }
                ButtonRect(
                    button, (*(long far *)window),
                    ((*(int far *)window) + (*(int far *)(window + 4))) - 1,
                    ((*(int far *)(window + 2)) + (*(int far *)(window + 6))) -
                        1,
                    (char far *)&x, (char far *)&y, EditModemCtrl);
                break;
            }
            if (key) {
                break;
            }
        poll:
        }
    dialog:
        button = DoDialog(window, x, y, 29, EditModemCtrl);
        for (;;) {
            if (button < 0) {
                goto poll;
            }
            switch (button) {
            case 0:
                if (!ApplyModem())
                    goto poll;
                else
                    goto done;
            case 1:
                strcpy(ModemInit, HostBuffer, HostBufSeg);
                strcpy(ModemAnswer,
                       ((char far *)MK_FP(HostBufSeg, HostBuffer)) + 45);
                strcpy(ResetString,
                       ((char far *)MK_FP(HostBufSeg, HostBuffer)) + 90);
                strcpy(DialTime,
                       ((char far *)MK_FP(HostBufSeg, HostBuffer)) + 135);
                goto done;

            case 2:
                if (!(ApplyModem())) {
                    goto poll;
                }
                save = 1;
                goto done;
            case 3:
                ShowHelp(301);
                goto poll;
            case 13:
                choice =
                    Choose((*(int far *)window) + 413,
                           (*(int far *)(window + 2)) + 127, 6, TermCom1Ptr,
                           ModemTxtComPorts, EditPort - 1, 569);
                if (choice >= 0 && choice < 4) {
                    (*(long *)&ModemLabel1Ptr[button * 56]) =
                        (*(long *)&MenuLabel264Ptr[choice << 2]);
                    HideMouse();
                    ShowButton(window, button, EditModemCtrl);
                    ShowMouse();
                    EditPort = choice + 1;
                    goto poll;
                }
                if (choice != 5) {
                    goto poll;
                }
                ShowHelp(569);
                continue;
            case 14:
                switch ((long)MK_FP(EditBaudHi, EditBaud)) {
                case 300L:
                    choice = 0;
                    break;
                case 1200L:
                    choice = 1;
                    break;
                case 2400L:
                    choice = 2;
                    break;
                case 4800L:
                    choice = 3;
                    break;
                case 9600L:
                    choice = 4;
                    break;
                case 19200L:
                    choice = 5;
                    break;
                case 38400L:
                    choice = 6;
                    break;
                case 57600L:
                    choice = 7;
                    break;
                case 115200L:
                    choice = 8;
                    break;
                }
                break;
            case 15:
                goto bits;
            case 16:
                goto parity;
            case 17:
                goto stops;
            default:
                goto poll;
            }
            choice = Choose((*(int far *)window) + 413,
                            (*(int far *)(window + 2)) + 153, 11,
                            Term300BaudPtr, ModemTxtBaudRates, choice, 570);
            if (choice >= 0 && choice < 9) {
                (*(long *)&ModemLabel1Ptr[button * 56]) =
                    (*(long *)&MenuLabel274Ptr[choice << 2]);
                HideMouse();
                ShowButton(window, button, EditModemCtrl);
                ShowMouse();
                switch (choice) {
                case 0:
                    EditBaudHi = 0;
                    EditBaud = 300U;
                    goto poll;
                case 1:
                    EditBaudHi = 0;
                    EditBaud = 1200U;
                    goto poll;
                case 2:
                    EditBaudHi = 0;
                    EditBaud = 2400U;
                    goto poll;
                case 3:
                    EditBaudHi = 0;
                    EditBaud = 4800U;
                    goto poll;
                case 4:
                    EditBaudHi = 0;
                    EditBaud = 9600U;
                    goto poll;
                case 5:
                    EditBaudHi = 0;
                    EditBaud = 19200U;
                    goto poll;
                case 6:
                    EditBaudHi = 0;
                    EditBaud = 38400U;
                    goto poll;
                case 7:
                    EditBaudHi = 0;
                    EditBaud = 57600U;
                    goto poll;
                case 8:
                    EditBaudHi = 1;
                    EditBaud = 49664U;
                    goto poll;
                default:
                    goto poll;
                }
            }
            if (choice != 10) {
                goto poll;
            }
            ShowHelp(570);
            continue;
        bits:
            if (EditBits == 8) {
                choice = 0;
            } else {
                choice = 1;
            }
            choice = Choose((*(int far *)window) + 413,
                            (*(int far *)(window + 2)) + 179, 4, Term8BitsPtr,
                            ModemTxtDataBits2, choice, 571);
            if (choice >= 0 && choice < 2) {
                (*(long *)&ModemLabel1Ptr[button * 56]) =
                    (*(long *)&MenuLabel292Ptr[choice << 2]);
                HideMouse();
                ShowButton(window, button, EditModemCtrl);
                ShowMouse();
                switch (choice) {
                case 0:
                    EditBits = 8;
                    goto poll;
                case 1:
                    EditBits = 7;
                    goto poll;
                default:
                    goto poll;
                }
            }
            if (choice != 3) {
                goto poll;
            }
            ShowHelp(571);
            continue;
        parity:
            choice = Choose((*(int far *)window) + 413,
                            (*(int far *)(window + 2)) + 205, 5,
                            TermNoParityPtr, ModemTxtParity2, EditParity, 572);
            if (choice >= 0 && choice < 3) {
                (*(long *)&ModemLabel1Ptr[button * 56]) =
                    (*(long *)&MenuLabel296Ptr[choice << 2]);
                HideMouse();
                ShowButton(window, button, EditModemCtrl);
                ShowMouse();
                EditParity = ((char)choice);
                goto poll;
            }
            if (choice != 4) {
                goto poll;
            }
            ShowHelp(572);
            continue;
        stops:
            if (EditStops == 1) {
                choice = 0;
            } else {
                choice = 1;
            }
            choice = Choose((*(int far *)window) + 413,
                            (*(int far *)(window + 2)) + 231, 4, Term1BitPtr,
                            ModemTxtStopBits2, choice, 573);
            if (choice >= 0 && choice < 2) {
                (*(long *)&ModemLabel1Ptr[button * 56]) =
                    (*(long *)&MenuLabel264Ptr2[choice << 2]);
                HideMouse();
                ShowButton(window, button, EditModemCtrl);
                ShowMouse();
                switch (choice) {
                case 0:
                    EditStops = 1;
                    goto poll;
                case 1:
                    EditStops = 2;
                    goto poll;
                default:
                    goto poll;
                }
            }
            if (choice != 3) {
                goto poll;
            }
            ShowHelp(573);
        }
    done:
        CloseWindow(window);
        StatusVisible = status;
        DrawStatus();
        if (save) {
            WriteSetup();
        }
    }
}
