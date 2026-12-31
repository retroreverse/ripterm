/* Edit options. */

extern int DefaultStatus;
extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern int StatusVisible;
extern char OptOkRect[];
extern char OptTxtModemSettingsDialo[];
extern char OptTxtGeneralSettings[];
extern char OptTxtValueSpecifiedOutR[];
extern long PaneSize;
extern int MaxY;
extern int MaxX;
extern char PrinterText[];
extern char HistoryTextSize[];
extern long far atol();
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
extern int far Message();
extern int far CloseWindow();
extern long far OpenWindow();
extern int far DoDialog();
extern int far ButtonRect();
extern int far ShowButton();
extern int far ShowButtons();
extern int far LowMemory();
extern int far WriteSetup();
extern int far ShowHelp();

int far GetOptions() { }
int far PutOptions() { }

void far EditOptions(void)
{
    int i, pos, k;
    char far *cursor;
    int temp;
    int temp2;
    int temp3;
    long offset;
    long offset2;
    char buf[6];
    char buf2[2];

    i = 0;
    GetOptions();
    strcpy(buf, HistoryTextSize);
    strcpy(buf2, PrinterText);
    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
            (ViewBottom = MaxY), 1);
    }
    if (!(cursor = (char far *)OpenWindow(0, 20, 640, 290, 7, 7, 13))) {
        LowMemory(PaneSize, OptTxtModemSettingsDialo);
    } else {
        HideMouse();
        setcolor(0);
        settextstyle(0, 0, 1);
        settextjustify(0, 2);
        pos = textwidth((offset2 = OptTxtGeneralSettings));
        setcolor(0);
        outtextxy((*(int far *)cursor) + ((640 - pos) / 2), (*(int far
            *)(cursor + 2)) + 12, offset2);
        setcolor(14);
        outtextxy(((*(int far *)cursor) + ((640 - pos) / 2)) - 1, (*(int far
            *)(cursor + 2)) + 11, offset2);
        RaisedBox((*(int far *)cursor) + 10, (*(int far *)(cursor + 2)) + 8,
            ((*(int far *)cursor) + (*(int far *)(cursor + 4))) - 10, ((*(int
            far *)(cursor + 2)) + (*(int far *)(cursor + 6))) - 9);
        setcolor(8);
        line(11, 42, 629, 42);
        setcolor(15);
        line(11, 43, 629, 43);
        ShowButtons(cursor, 25, OptOkRect);
        for (;;) {
            ShowMouse();
            while (!((GetMouse((char far *)&temp, (char far *)&temp2)) & 1)) {
                pos = bioskey(1);
                temp3 = bioskey(2);
                k = pos;
                k >>= 8;
                k &= 255;
                pos &= 255;
                if (pos == 27) {
                    bioskey(0);
                    goto doCloseWindow;
                }
                if ((!pos && k) || (k && temp3 & 8)) {
                    switch (k) {
                    case 24:
                    case 28:
                        bioskey(0);
                        k = 0;
                        break;
                    case 38:
                        bioskey(0);
                        k = 1;
                        break;
                    case 47:
                        bioskey(0);
                        k = 2;
                        break;
                    case 35:
                    case 59:
                        bioskey(0);
                        k = 3;
                        break;
                    case 31:
                        bioskey(0);
                        k = 5;
                        break;
                    case 17:
                        bioskey(0);
                        k = 6;
                        break;
                    case 48:
                        bioskey(0);
                        k = 7;
                        break;
                    case 18:
                        bioskey(0);
                        k = 8;
                        break;
                    case 45:
                        bioskey(0);
                        k = 9;
                        break;
                    case 33:
                        bioskey(0);
                        k = 10;
                        break;
                    case 37:
                        bioskey(0);
                        k = 11;
                        break;
                    case 50:
                        bioskey(0);
                        k = 12;
                        break;
                    case 30:
                        bioskey(0);
                        k = 13;
                        break;
                    case 19:
                        bioskey(0);
                        k = 14;
                        break;
                    case 44:
                        bioskey(0);
                        k = 15;
                        break;
                    case 46:
                        bioskey(0);
                        k = 4;
                        break;
                    case 32:
                        bioskey(0);
                        k = 17;
                        break;
                    case 22:
                        bioskey(0);
                        k = 18;
                        break;
                    case 25:
                        bioskey(0);
                        k = 22;
                        break;
                    case 20:
                        bioskey(0);
                        k = 23;
                        break;
                    case 49:
                        bioskey(0);
                        k = 24;
                        break;
                    default:
                        if (pos) {
                            goto resume2;
                        }
                        bioskey(0);
                        KeyClick();
                        continue;
                    }
                    ButtonRect(k, (*(long far *)cursor), ((*(int far
                        *)cursor) + (*(int far *)(cursor + 4))) - 1, ((*(int
                        far *)(cursor + 2)) + (*(int far *)(cursor + 6))) - 1,
                        (char far *)&temp, (char far *)&temp2, OptOkRect);
                    break;
                }
                if (pos) {
                    break;
                }
            resume:;
            }
        resume2:;
            k = DoDialog(cursor, temp, temp2, 25, OptOkRect);
            if (k < 0) {
                goto resume;
            }
            switch (k) {
            case 0:
                PutOptions();
                goto doCloseWindow;
            case 2:
                PutOptions();
                i = 1;
                goto doCloseWindow;
            case 3:
                ShowHelp(565);
                goto resume;
            case 4:
                offset = atol(HistoryTextSize);
                if (offset < 5L || offset > 64L) {
                    Message(357, OptTxtValueSpecifiedOutR);
                    strcpy(HistoryTextSize, buf);
                    HideMouse();
                    ShowButton(cursor, 4, OptOkRect);
                    continue;
                }
                break;
            case 1:
                goto doCloseWindow;
            case 22:
                goto resume3;
            default:
                goto resume;
            }
            strcpy(buf, HistoryTextSize);
            goto resume;
        resume3:;
            k = atol(PrinterText);
            if (k >= 0 && k <= 3) {
                break;
            }
            Message(357, OptTxtValueSpecifiedOutR);
            strcpy(PrinterText, buf2);
            HideMouse();
            ShowButton(cursor, 22, OptOkRect);
        }
        strcpy(buf2, PrinterText);
        goto resume;
    doCloseWindow:;
        CloseWindow(cursor);
        StatusVisible = DefaultStatus;
        DrawStatus();
        if (i) {
            WriteSetup();
        }
    }
}
