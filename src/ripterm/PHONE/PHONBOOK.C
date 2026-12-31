/* Display and run the dialing directory dialog. */

#include <bios.h>
#include <stddef.h>

typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
} Window;

extern int PhoneHandle, FirstEntry;  /* Used together in PhoneBook */
extern char PhoneBookFlag[];  /* Referenced by PhoneBook */
extern char Marked[];  /* Marked shared across routines */
extern char TermTxt250[];  /* Display text for EditEntries */
extern char PhoneMark[];  /* Phone mark shared across routines */
extern int PhoneData4, TransferValue;  /* Used together in PhoneBook */
extern char PhoneTxtDialingDirectory[];  /* Display text for PhoneBook */
extern int KeyScan, KeyCode;  /* Used together in EditEntry */
extern void far KeyClick();
extern void far ResetScreen();
extern void far RaiseEdge();
extern int far GetMouse();
extern void far ShowMouse();
extern void far HideMouse();
extern void far SunkenRim();
extern void far line();
extern void far CloseWindow();
extern Window far *far OpenWindow();
extern int far DoDialog();
extern void far ShowButton();
extern void far ShowButtons();
extern void far LowMemory();
extern void far DialMarked();
extern void far PrintDirectory();
extern void far FindEntry();
extern void far CopyEntries();
extern void far LoadDirectory();
extern void far setcolor();

/* Local call target for BCC. The object joiner resolves CountMarked in its own module. */
int far CountMarked() {}
/* Local call target for BCC. The object joiner resolves NoDirectory in its own module. */
void far NoDirectory() {}
/* Local call target for BCC. The object joiner resolves NoSelection in its own module. */
void far NoSelection() {}
/* Local call target for BCC. The object joiner resolves LoadPage in its own module. */
int far LoadPage() {}
/* Local call target for BCC. The object joiner resolves SelectRow in its own module. */
void far SelectRow() {}
/* Local call target for BCC. The object joiner resolves PhoneHome in its own module. */
void far PhoneHome() {}
/* Local call target for BCC. The object joiner resolves PhoneEnd in its own module. */
void far PhoneEnd() {}
/* Local call target for BCC. The object joiner resolves PhonePgUp in its own module. */
void far PhonePgUp() {}
/* Local call target for BCC. The object joiner resolves PhonePgDn in its own module. */
void far PhonePgDn() {}
/* Local call target for BCC. The object joiner resolves PhoneUp in its own module. */
void far PhoneUp() {}
/* Local call target for BCC. The object joiner resolves PhoneDown in its own module. */
void far PhoneDown() {}
/* Local call target for BCC. The object joiner resolves EraseEntries in its own module. */
void far EraseEntries() {}
/* Local call target for BCC. The object joiner resolves MarkRange in its own module. */
void far MarkRange() {}
/* Local call target for BCC. The object joiner resolves ClearMarks in its own module. */
void far ClearMarks() {}
/* Local call target for BCC. The object joiner resolves ShowMarks in its own module. */
void far ShowMarks() {}
/* Local call target for BCC. The object joiner resolves PhoneFormat in its own module. */
void far PhoneFormat() {}
/* Local call target for BCC. The object joiner resolves PhoneHelp in its own module. */
void far PhoneHelp() {}
/* Local call target for BCC. The object joiner resolves EditEntries in its own module. */
void far EditEntries() {}
/* Local call target for BCC. The object joiner resolves FreeRows in its own module. */
void far FreeRows() {}
/* Local call target for BCC. The object joiner resolves AllocRows in its own module. */
int far AllocRows() {}

/* Display and run the dialing directory dialog. Uses NoDirectory and DialMarked. */
void far PhoneBook(void)
{
    Window far *win;  /* Result from OpenWindow */
    int mx, my, dial;  /* Passed to GetMouse, My, Dial */
    int i, btn;  /* Result from DoDialog */

    dial = 0;
    TransferValue = 1;
    if (PhoneHandle == -1) {
        NoDirectory();
        return;
    }
    if (!AllocRows()) {
        LowMemory(0L, PhoneTxtDialingDirectory);
        return;
    }
    if (!LoadPage()) {
        FreeRows();
        return;
    }
    PhoneData4 = 0;
    if ((win = OpenWindow(27, 12, 586, 310, 7, 7, 45)) == NULL) {
        LowMemory(0L, PhoneTxtDialingDirectory);
        FreeRows();
        return;
    }
    HideMouse();
    ShowButtons(win, 27, TermTxt250);
    setcolor(8);
    line(win->x + 20, win->y + 34, win->x + win->width - 19, win->y + 34);
    setcolor(15);
    line(win->x + 20, win->y + 35, win->x + win->width - 19, win->y + 35);
    setcolor(8);
    line(win->x + 20, win->y + 221, win->x + win->width - 19, win->y + 221);
    setcolor(15);
    line(win->x + 20, win->y + 222, win->x + win->width - 19, win->y + 222);
    SunkenRim(win->x + 527, win->y + 49, win->x + 547, win->y + 209);
    RaiseEdge(win->x + 530, win->y + 84, win->x + 544, win->y + 174, 2, 2);
    setcolor(0);
    line(win->x + 526, win->y + 49, win->x + 526, win->y + 209);
    line(win->x + 526, win->y + 65, win->x + 547, win->y + 65);
    line(win->x + 526, win->y + 193, win->x + 547, win->y + 193);
    line(win->x + 526, win->y + 81, win->x + 547, win->y + 81);
    line(win->x + 526, win->y + 177, win->x + 547, win->y + 177);
    if (CountMarked())
        ShowMarks(win, 1);
    ShowMouse();
    for (;;) {
        while (!(GetMouse(&mx, &my) & 1)) {
            KeyCode = bioskey(1);
            KeyScan = KeyCode >> 8;
            KeyCode = KeyCode & 0xff;
            if (KeyCode == 27) {
                bioskey(0);
                goto close_dlg;
            }
            if (KeyScan) {
                if (KeyCode == '!') {
                    SelectRow(win, 23, TermTxt250, MarkRange);
                    continue;
                }
                switch (KeyScan) {
                case 71:
                    bioskey(0);
                    PhoneHome(win);
                    continue;
                case 79:
                    bioskey(0);
                    PhoneEnd(win);
                    continue;
                case 57:
                    bioskey(0);
                    SelectRow(win, 24, TermTxt250, ClearMarks);
                    continue;
                case 73:
                    bioskey(0);
                    SelectRow(win, 19, TermTxt250, PhonePgUp);
                    continue;
                case 81:
                    bioskey(0);
                    SelectRow(win, 20, TermTxt250, PhonePgDn);
                    continue;
                case 72:
                    bioskey(0);
                    SelectRow(win, 17, TermTxt250, PhoneUp);
                    continue;
                case 80:
                    bioskey(0);
                    SelectRow(win, 18, TermTxt250, PhoneDown);
                    continue;
                case 18:
                    bioskey(0);
                    SelectRow(win, 11, TermTxt250, EditEntries);
                    continue;
                case 37:
                    bioskey(0);
                    SelectRow(win, 12, TermTxt250, EraseEntries);
                    continue;
                case 31:
                    bioskey(0);
                    SelectRow(win, 13, TermTxt250, CopyEntries);
                    continue;
                case 38:
                    bioskey(0);
                    SelectRow(win, 14, TermTxt250, LoadDirectory);
                    continue;
                case 33:
                    bioskey(0);
                    SelectRow(win, 15, TermTxt250, FindEntry);
                    continue;
                case 25:
                    bioskey(0);
                    SelectRow(win, 16, TermTxt250, PrintDirectory);
                    continue;
                case 28:
                    bioskey(0);
                    SelectRow(win, 21, TermTxt250, NULL);
                    if (!CountMarked()) {
                        KeyClick();
                    } else {
                        dial = 1;
                        goto close_dlg;
                    }
                    continue;
                case 32:
                    bioskey(0);
                    SelectRow(win, 21, TermTxt250, NULL);
                    if (!CountMarked()) {
                        NoSelection();
                    } else {
                        dial = 1;
                        goto close_dlg;
                    }
                    continue;
                case 46:
                    bioskey(0);
                    SelectRow(win, 22, TermTxt250, NULL);
                    goto close_dlg;
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                    SelectRow(win, 23, TermTxt250, MarkRange);
                    if (CountMarked())
                        ShowMarks(win, 1);
                    continue;
                case 50:
                    bioskey(0);
                    SelectRow(win, 23, TermTxt250, MarkRange);
                    continue;
                case 22:
                    bioskey(0);
                    SelectRow(win, 24, TermTxt250, ClearMarks);
                    continue;
                case 20:
                    bioskey(0);
                    SelectRow(win, 25, TermTxt250, PhoneFormat);
                    continue;
                case 35:
                case 59:
                    bioskey(0);
                    SelectRow(win, 26, TermTxt250, PhoneHelp);
                    continue;
                case 120:
                case 121:
                case 122:
                case 123:
                case 124:
                case 125:
                case 126:
                case 127:
                case 128:
                case 129:
                    if (KeyScan >= 120)
                        KeyScan -= 120;
                    else
                        KeyScan -= 2;
                    KeyScan++;
                    bioskey(0);
                    HideMouse();
                    if (PhoneMark[KeyScan * 56] != 0)
                        PhoneMark[KeyScan * 56] = 0;
                    else
                        PhoneMark[KeyScan * 56] = 1;
                    PhoneBookFlag[FirstEntry + KeyScan] =
                        PhoneMark[KeyScan * 56];
                    ShowButton(win, KeyScan, TermTxt250);
                    if (!(bioskey(2) & 3)) {
                        for (i = 0; i < 100; i++) {
                            if (FirstEntry + KeyScan - 1 != i)
                                Marked[i] = 0;
                        }
                        for (i = 1; i <= 10; i++) {
                            if (KeyScan != i && PhoneMark[i * 56] != 0) {
                                PhoneMark[i * 56] = 0;
                                ShowButton(win, i, TermTxt250);
                            }
                        }
                    }
                    ShowMarks(win, CountMarked());
                    ShowMouse();
                    continue;
                default:
                    bioskey(0);
                    KeyClick();
                    continue;
                }
            }
            if (KeyCode) {
                bioskey(0);
                KeyClick();
            }
        }
        btn = DoDialog(win, mx, my, 27, TermTxt250);
        if (btn >= 0) {
            switch (btn) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                HideMouse();
                PhoneBookFlag[FirstEntry + btn] = PhoneMark[btn * 56];
                if (!(bioskey(2) & 3)) {
                    for (i = 0; i < 100; i++) {
                        if (FirstEntry + btn - 1 != i)
                            Marked[i] = 0;
                    }
                    for (i = 1; i <= 10; i++) {
                        if (btn != i && PhoneMark[i * 56] != 0) {
                            PhoneMark[i * 56] = 0;
                            ShowButton(win, i, TermTxt250);
                        }
                    }
                }
                ShowMarks(win, CountMarked());
                ShowMouse();
                break;
            case 11:
                EditEntries(win);
                break;
            case 12:
                EraseEntries(win);
                break;
            case 13:
                CopyEntries(win);
                break;
            case 14:
                LoadDirectory(win);
                break;
            case 15:
                FindEntry(win);
                break;
            case 16:
                PrintDirectory(win);
                break;
            case 17:
                PhoneUp(win);
                break;
            case 18:
                PhoneDown(win);
                break;
            case 19:
                PhonePgUp(win);
                break;
            case 20:
                PhonePgDn(win);
                break;
            case 21:
                if (!CountMarked()) {
                    NoSelection();
                } else {
                    dial = 1;
                    goto close_dlg;
                }
                break;
            case 22:
                goto close_dlg;
            case 23:
                MarkRange(win);
                if (CountMarked())
                    ShowMarks(win, 1);
                break;
            case 24:
                ClearMarks(win);
                break;
            case 25:
                PhoneFormat(win);
                break;
            case 26:
                PhoneHelp(win);
                break;
            }
        }
    }
close_dlg:
    CloseWindow(win);
    FreeRows();
    if (dial) {
        ResetScreen();
        DialMarked();
    }
}
