/* Display and run the dialing directory dialog. */

#include <bios.h>
#include <stddef.h>

typedef struct {
    int x, y, width, height;
} Window;

extern int PhoneHandle, FirstEntry;
extern char PhoneBookFlag[];
extern char Marked[];
extern char TermTxt250[];
extern char PhoneMark[];
extern int PhoneData4, TransferValue;
extern char PhoneTxtDialingDirectory[];
extern int KeyScan, KeyCode;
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

int far CountMarked() {}
void far NoDirectory() {}
void far NoSelection() {}
int far LoadPage() {}
void far SelectRow() {}
void far PhoneHome() {}
void far PhoneEnd() {}
void far PhonePgUp() {}
void far PhonePgDn() {}
void far PhoneUp() {}
void far PhoneDown() {}
void far EraseEntries() {}
void far MarkRange() {}
void far ClearMarks() {}
void far ShowMarks() {}
void far PhoneFormat() {}
void far PhoneHelp() {}
void far EditEntries() {}
void far FreeRows() {}
int far AllocRows() {}

void far PhoneBook(void)
{
    Window far *win;
    int mx, my, dial;
    int i, btn;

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
                case 0x47:
                    bioskey(0);
                    PhoneHome(win);
                    continue;
                case 0x4f:
                    bioskey(0);
                    PhoneEnd(win);
                    continue;
                case 0x39:
                    bioskey(0);
                    SelectRow(win, 24, TermTxt250, ClearMarks);
                    continue;
                case 0x49:
                    bioskey(0);
                    SelectRow(win, 19, TermTxt250, PhonePgUp);
                    continue;
                case 0x51:
                    bioskey(0);
                    SelectRow(win, 20, TermTxt250, PhonePgDn);
                    continue;
                case 0x48:
                    bioskey(0);
                    SelectRow(win, 17, TermTxt250, PhoneUp);
                    continue;
                case 0x50:
                    bioskey(0);
                    SelectRow(win, 18, TermTxt250, PhoneDown);
                    continue;
                case 0x12:
                    bioskey(0);
                    SelectRow(win, 11, TermTxt250, EditEntries);
                    continue;
                case 0x25:
                    bioskey(0);
                    SelectRow(win, 12, TermTxt250, EraseEntries);
                    continue;
                case 0x1f:
                    bioskey(0);
                    SelectRow(win, 13, TermTxt250, CopyEntries);
                    continue;
                case 0x26:
                    bioskey(0);
                    SelectRow(win, 14, TermTxt250, LoadDirectory);
                    continue;
                case 0x21:
                    bioskey(0);
                    SelectRow(win, 15, TermTxt250, FindEntry);
                    continue;
                case 0x19:
                    bioskey(0);
                    SelectRow(win, 16, TermTxt250, PrintDirectory);
                    continue;
                case 0x1c:
                    bioskey(0);
                    SelectRow(win, 21, TermTxt250, NULL);
                    if (!CountMarked()) {
                        KeyClick();
                    } else {
                        dial = 1;
                        goto close_dlg;
                    }
                    continue;
                case 0x20:
                    bioskey(0);
                    SelectRow(win, 21, TermTxt250, NULL);
                    if (!CountMarked()) {
                        NoSelection();
                    } else {
                        dial = 1;
                        goto close_dlg;
                    }
                    continue;
                case 0x2e:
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
                case 0x32:
                    bioskey(0);
                    SelectRow(win, 23, TermTxt250, MarkRange);
                    continue;
                case 0x16:
                    bioskey(0);
                    SelectRow(win, 24, TermTxt250, ClearMarks);
                    continue;
                case 0x14:
                    bioskey(0);
                    SelectRow(win, 25, TermTxt250, PhoneFormat);
                    continue;
                case 0x23:
                case 0x3b:
                    bioskey(0);
                    SelectRow(win, 26, TermTxt250, PhoneHelp);
                    continue;
                case 0x78:
                case 0x79:
                case 0x7a:
                case 0x7b:
                case 0x7c:
                case 0x7d:
                case 0x7e:
                case 0x7f:
                case 0x80:
                case 0x81:
                    if (KeyScan >= 0x78)
                        KeyScan -= 0x78;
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
