/* Edit prefixes. */

extern char PrefixOkRect[];  /* Referenced by EditPrefixes */
extern char PrefixCtrl[];  /* Shared by EditPrefixes and GetPrefixes */
extern char PrefixCtrl6;  /* Prefix ctrl 6 shared across routines */
extern char PrefixCtrl7;  /* Prefix ctrl 7 shared across routines */
extern char PrefixCtrl8;  /* Prefix ctrl 8 shared across routines */
extern char PrefixCtrl11;  /* Prefix ctrl 11 shared across routines */
extern char PrefixCtrl12;  /* Prefix ctrl 12 shared across routines */
extern char PrefixData;  /* Prefix data shared across routines */
extern char PrefixTxtPrefixSuffixEditor[];  /* Display text for EditPrefixes */
extern char PrefixTxtModemPrefixSuffixE[];  /* Display text for EditPrefixes */
extern char PrefixTxtModemPrefixes[];  /* Display text for EditPrefixes */
extern char PrefixTxtModemSuffixes[];  /* Display text for EditPrefixes */
extern int far bioskey();
extern int far outtextxy();
extern int far setcolor();
extern int far settextjustify();
extern int far settextstyle();
extern int far RaisedBox();
extern int far KeyClick();
extern int far GetMouse();
extern int far ShowMouse();
extern int far HideMouse();
extern int far CloseWindow();
extern long far OpenWindow();
extern int far DoDialog();
extern int far ButtonRect();
extern int far ShowButton();
extern int far ShowButtons();
extern int far LowMemory();
extern int far ShowHelp();

/* Local call target for BCC. The object joiner resolves GetPrefixes in its own module. */
int far GetPrefixes() { }
/* Local call target for BCC. The object joiner resolves PutPrefixes in its own module. */
int far PutPrefixes() { }

/* Edit prefixes. Uses GetPrefixes and CloseWindow. */
void far EditPrefixes(void)
{
    int value, j, count;  /* Result from bioskey, Dispatch selector */
    int temp;
    int temp2;
    char far *cursor;  /* Result from OpenWindow */

    GetPrefixes();
    if (!(cursor = (char far *)OpenWindow(10, 58, 620, 190, 7, 7, 13))) {
        LowMemory(0L, PrefixTxtPrefixSuffixEditor);
    } else {
        HideMouse();
        settextstyle(0, 0, 1);
        settextjustify(0, 2);
        setcolor(0);
        outtextxy((*(int far *)cursor) + 200, (*(int far *)(cursor + 2)) + 16,
            PrefixTxtModemPrefixSuffixE);
        setcolor(14);
        outtextxy((*(int far *)cursor) + 199, (*(int far *)(cursor + 2)) + 15,
            PrefixTxtModemPrefixSuffixE);
        RaisedBox((*(int far *)cursor) + 10, (*(int far *)(cursor + 2)) + 8,
            ((*(int far *)cursor) + (*(int far *)(cursor + 4))) - 11, ((*(int
            far *)(cursor + 2)) + (*(int far *)(cursor + 6))) - 9);
        RaisedBox((*(int far *)cursor) + 21, (*(int far *)(cursor + 2)) + 36,
            (*(int far *)cursor) + 382, (*(int far *)(cursor + 2)) + 136);
        RaisedBox((*(int far *)cursor) + 396, (*(int far *)(cursor + 2)) + 36,
            (*(int far *)cursor) + 597, (*(int far *)(cursor + 2)) + 136);
        setcolor(0);
        outtextxy((*(int far *)cursor) + 144, (*(int far *)(cursor + 2)) + 40,
            PrefixTxtModemPrefixes);
        setcolor(15);
        outtextxy((*(int far *)cursor) + 143, (*(int far *)(cursor + 2)) + 39,
            PrefixTxtModemPrefixes);
        setcolor(0);
        outtextxy((*(int far *)cursor) + 443, (*(int far *)(cursor + 2)) + 40,
            PrefixTxtModemSuffixes);
        setcolor(15);
        outtextxy((*(int far *)cursor) + 442, (*(int far *)(cursor + 2)) + 39,
            PrefixTxtModemSuffixes);
        ShowButtons(cursor, 15, PrefixOkRect);
        for (;;) {
            ShowMouse();
            while (!((GetMouse((char far *)&temp, (char far *)&temp2)) & 1)) {
                value = bioskey(1);
                j = bioskey(2);
                count = value;
                count >>= 8;
                count &= 255;
                value &= 255;
                if (value == 27) {
                    bioskey(0);
                    goto doCloseWindow;
                }
                if ((!value && count) || count) {
                    switch (count) {
                    case 37:
                        bioskey(0);
                        j = 0;
                        break;
                    case 38:
                        bioskey(0);
                        j = 1;
                        break;
                    case 2:
                        bioskey(0);
                        j = 6;
                        break;
                    case 15:
                    case 120:
                        bioskey(0);
                        j = 3;
                        break;
                    case 3:
                        bioskey(0);
                        j = 7;
                        break;
                    case 121:
                        bioskey(0);
                        j = 4;
                        break;
                    case 4:
                        bioskey(0);
                        j = 8;
                        break;
                    case 122:
                        bioskey(0);
                        j = 5;
                        break;
                    case 30:
                        bioskey(0);
                        if (j & 8) {
                            j = 9;
                            break;
                        }
                        j = 12;
                        break;
                    case 48:
                        bioskey(0);
                        if (j & 8) {
                            j = 10;
                            break;
                        }
                        j = 13;
                        break;
                    case 46:
                        bioskey(0);
                        if (j & 8) {
                            j = 11;
                            break;
                        }
                        j = 14;
                        break;
                    case 35:
                    case 59:
                        j = 2;
                        bioskey(0);
                        break;
                    default:
                        if (value) {
                            goto resume2;
                        }
                        bioskey(0);
                        KeyClick();
                        continue;
                    }
                    ButtonRect(j, (*(long far *)cursor), ((*(int far
                        *)cursor) + (*(int far *)(cursor + 4))) - 1, ((*(int
                        far *)(cursor + 2)) + (*(int far *)(cursor + 6))) - 1,
                        (char far *)&temp, (char far *)&temp2, PrefixOkRect);
                    break;
                }
                if (value) {
                    break;
                }
            resume:;
            }
        resume2:;
            j = DoDialog(cursor, temp, temp2, 15, PrefixOkRect);
            if (j < 0) {
                goto resume;
            }
            switch (j) {
            case 0:
                PutPrefixes();
                break;
            case 2:
                ShowHelp(546);
                goto resume;
            case 6:
            case 7:
            case 8:
                PrefixCtrl6 = 0;
                PrefixCtrl7 = 0;
                PrefixCtrl8 = 0;
                PrefixCtrl[j * 56] = 1;
                HideMouse();
                ShowButton(cursor, 6, PrefixOkRect);
                ShowButton(cursor, 7, PrefixOkRect);
                ShowButton(cursor, 8, PrefixOkRect);
                continue;
            case 12:
            case 13:
            case 14:
                PrefixCtrl11 = 0;
                PrefixCtrl12 = 0;
                PrefixData = 0;
                PrefixCtrl[j * 56] = 1;
                HideMouse();
                ShowButton(cursor, 12, PrefixOkRect);
                ShowButton(cursor, 13, PrefixOkRect);
                ShowButton(cursor, 14, PrefixOkRect);
                continue;
            case 1:
                break;
            default:
                goto resume;
            }
            break;
        }
    doCloseWindow:;
        CloseWindow(cursor);
        ShowMouse();
    }
}
