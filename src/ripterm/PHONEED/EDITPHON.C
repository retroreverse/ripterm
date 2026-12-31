/* Run the phone directory entry editor dialog. */

#include <bios.h>
#include <string.h>

typedef struct {
    int x, y, width, height;
} Window;

extern char far *MenuLabel264Ptr[];
extern char TermCom1Ptr[];
extern char far *MenuLabel274Ptr[];
extern char Term300BaudPtr[];
extern char far *MenuLabel292Ptr[];
extern char Term8BitsPtr[];
extern char far *MenuLabel296Ptr[];
extern char TermNoParityPtr[];
extern char far *MenuLabel264Ptr2[];
extern char Term1BitPtr[];
extern char far *MenuLabel305Ptr[];
extern char TermDefaultPtr[];
extern char far *MenuLabel305Ptr2[];
extern char TermDefaultPtr2[];
extern char PhoneEdOkRect[];
extern char PhoneEdOkPtr[];
extern char EditEntryValue[];
extern char PhoneEdTxtPhoneEditor[], PhoneEdTxtPhoneEntryEditor[];
extern char PhoneEdTxtComPorts[], PhoneEdTxtBaudRates[];
extern char PhoneEdTxtDataBits2[], PhoneEdTxtParity2[];
extern char PhoneEdTxtStopBits2[], PhoneEdTxtDialingPrefix[];
extern char PhoneEdTxtDialingSuffix[];
extern long PaneSize;
extern char PhoneEdFlag2, PhoneEdFlag;
extern char EditParity, EditStops, EditBits;
extern long EditBaud;
extern int EditPort;
extern int ShiftState, KeyScan, KeyCode;
extern void far KeyClick();
extern int far GetMouse();
extern void far ShowMouse();
extern void far HideMouse();
extern void far line();
extern int far Choose();
extern void far CloseWindow();
extern Window far *far OpenWindow();
extern int far DoDialog();
extern void far ButtonRect();
extern void far ShowButton();
extern void far ShowButtons();
extern void far LowMemory();
extern void far ShowHelp();
extern void far outtextxy();
extern void far setcolor();
extern void far settextjustify();
extern void far settextstyle();

void far GetEntry() {}
void far PutEntry() {}

int far EditEntry(void far *unused, void far *entry)
{
    Window far *win;
    int sel, mx, my;
    int canceled, btn;

    if (unused)
        ;
    GetEntry(entry);
    if ((win = OpenWindow(54, 119, 532, 177, 7, 7, 29)) == NULL) {
        LowMemory(PaneSize, PhoneEdTxtPhoneEditor);
        return 0;
    }
    HideMouse();
    settextstyle(0, 0, 1);
    settextjustify(0, 2);
    setcolor(0);
    outtextxy(win->x + 195, win->y + 11, PhoneEdTxtPhoneEntryEditor);
    setcolor(14);
    outtextxy(win->x + 194, win->y + 10, PhoneEdTxtPhoneEntryEditor);
    setcolor(8);
    line(62, 140, 577, 140);
    setcolor(15);
    line(62, 141, 577, 141);
    ShowButtons(win, 24, PhoneEdOkRect);
    ShowMouse();
    for (;;) {
        while (!(GetMouse(&mx, &my) & 1)) {
            KeyCode = bioskey(1);
            ShiftState = bioskey(2);
            KeyScan = (KeyCode >> 8) & 0xff;
            KeyCode = KeyCode & 0xff;
            if (KeyCode == 27) {
                bioskey(0);
                canceled = 1;
                goto close_dlg;
            }
            if ((!KeyCode && KeyScan) || (KeyScan && (ShiftState & 8))) {
                switch (KeyScan) {
                case 0x18:
                    bioskey(0);
                    canceled = 0;
                    goto close_dlg;
                case 0x10:
                    bioskey(0);
                    canceled = 1;
                    goto close_dlg;
                case 0x23:
                case 0x3b:
                    bioskey(0);
                    ShowHelp(521);
                    continue;
                case 0x31:
                    bioskey(0);
                    btn = 3;
                    break;
                case 0x19:
                    bioskey(0);
                    btn = 4;
                    break;
                case 0x17:
                    bioskey(0);
                    btn = 5;
                    break;
                case 0x2e:
                    bioskey(0);
                    btn = 9;
                    break;
                case 0x30:
                    bioskey(0);
                    btn = 10;
                    break;
                case 0x20:
                    bioskey(0);
                    btn = 11;
                    break;
                case 0x1e:
                    bioskey(0);
                    btn = 12;
                    break;
                case 0x1f:
                    bioskey(0);
                    btn = 13;
                    break;
                case 0x2d:
                    bioskey(0);
                    btn = 14;
                    break;
                case 0x16:
                    bioskey(0);
                    btn = 15;
                    break;
                case 0x12:
                    bioskey(0);
                    btn = 23;
                    break;
                default:
                    if (!KeyCode) {
                        bioskey(0);
                        KeyClick();
                        continue;
                    }
                    goto do_dlg;
                }
                ButtonRect(btn, win->x, win->y, win->x + win->width - 1,
                           win->y + win->height - 1, &mx, &my,
                           PhoneEdOkRect);
                break;
            }
            if (KeyCode)
                break;
        }
    do_dlg:
        btn = DoDialog(win, mx, my, 24, PhoneEdOkRect);
    dispatch:
        if (btn >= 0) {
            switch (btn) {
            case 0:
                canceled = 0;
                goto close_dlg;
            case 1:
                canceled = 1;
                goto close_dlg;
            case 2:
                ShowHelp(521);
                break;
            case 5:
                strupr(*(char far * *)&EditEntryValue[btn * 56]);
                HideMouse();
                ShowButton(win, btn, PhoneEdOkRect);
                ShowMouse();
                break;
            case 9:
                sel = Choose(win->x + 415, win->y + 34, 6, TermCom1Ptr,
                             PhoneEdTxtComPorts, EditPort - 1, 550);
                if (sel >= 0 && sel < 4) {
                    *(char far * *)&PhoneEdOkPtr[btn * 56] =
                        MenuLabel264Ptr[sel];
                    HideMouse();
                    ShowButton(win, btn, PhoneEdOkRect);
                    ShowMouse();
                    EditPort = sel + 1;
                } else if (sel == 5) {
                    ShowHelp(550);
                    goto dispatch;
                }
                break;
            case 10:
                switch (EditBaud) {
                case 300L:
                    sel = 0;
                    break;
                case 1200L:
                    sel = 1;
                    break;
                case 2400L:
                    sel = 2;
                    break;
                case 4800L:
                    sel = 3;
                    break;
                case 9600L:
                    sel = 4;
                    break;
                case 19200L:
                    sel = 5;
                    break;
                case 38400L:
                    sel = 6;
                    break;
                case 57600L:
                    sel = 7;
                    break;
                case 115200L:
                    sel = 8;
                    break;
                }
                sel = Choose(win->x + 415, win->y + 60, 11, Term300BaudPtr,
                             PhoneEdTxtBaudRates, sel, 551);
                if (sel >= 0 && sel < 9) {
                    *(char far * *)&PhoneEdOkPtr[btn * 56] =
                        MenuLabel274Ptr[sel];
                    HideMouse();
                    ShowButton(win, btn, PhoneEdOkRect);
                    ShowMouse();
                    switch (sel) {
                    case 0:
                        EditBaud = 300L;
                        break;
                    case 1:
                        EditBaud = 1200L;
                        break;
                    case 2:
                        EditBaud = 2400L;
                        break;
                    case 3:
                        EditBaud = 4800L;
                        break;
                    case 4:
                        EditBaud = 9600L;
                        break;
                    case 5:
                        EditBaud = 19200L;
                        break;
                    case 6:
                        EditBaud = 38400L;
                        break;
                    case 7:
                        EditBaud = 57600L;
                        break;
                    case 8:
                        EditBaud = 115200L;
                        break;
                    }
                } else if (sel == 10) {
                    ShowHelp(551);
                    goto dispatch;
                }
                break;
            case 11:
                if (EditBits == 8)
                    sel = 0;
                else
                    sel = 1;
                sel = Choose(win->x + 415, win->y + 86, 4, Term8BitsPtr,
                             PhoneEdTxtDataBits2, sel, 552);
                if (sel >= 0 && sel < 2) {
                    *(char far * *)&PhoneEdOkPtr[btn * 56] =
                        MenuLabel292Ptr[sel];
                    HideMouse();
                    ShowButton(win, btn, PhoneEdOkRect);
                    ShowMouse();
                    switch (sel) {
                    case 0:
                        EditBits = 8;
                        break;
                    case 1:
                        EditBits = 7;
                        break;
                    }
                } else if (sel == 3) {
                    ShowHelp(552);
                    goto dispatch;
                }
                break;
            case 12:
                sel = Choose(win->x + 415, win->y + 112, 5, TermNoParityPtr,
                             PhoneEdTxtParity2, EditParity, 553);
                if (sel >= 0 && sel < 3) {
                    *(char far * *)&PhoneEdOkPtr[btn * 56] =
                        MenuLabel296Ptr[sel];
                    HideMouse();
                    ShowButton(win, btn, PhoneEdOkRect);
                    ShowMouse();
                    EditParity = sel;
                } else if (sel == 4) {
                    ShowHelp(553);
                    goto dispatch;
                }
                break;
            case 13:
                if (EditStops == 1)
                    sel = 0;
                else
                    sel = 1;
                sel = Choose(win->x + 415, win->y + 138, 4, Term1BitPtr,
                             PhoneEdTxtStopBits2, sel, 554);
                if (sel >= 0 && sel < 2) {
                    *(char far * *)&PhoneEdOkPtr[btn * 56] =
                        MenuLabel264Ptr2[sel];
                    HideMouse();
                    ShowButton(win, btn, PhoneEdOkRect);
                    ShowMouse();
                    switch (sel) {
                    case 0:
                        EditStops = 1;
                        break;
                    case 1:
                        EditStops = 2;
                        break;
                    }
                } else if (sel == 3) {
                    ShowHelp(554);
                    goto dispatch;
                }
                break;
            case 14:
                sel = Choose(win->x + 269, win->y + 112, 6, TermDefaultPtr,
                             PhoneEdTxtDialingPrefix, PhoneEdFlag, 555);
                if (sel >= 0 && sel < 4) {
                    *(char far * *)&PhoneEdOkPtr[btn * 56] =
                        MenuLabel305Ptr[sel];
                    HideMouse();
                    ShowButton(win, btn, PhoneEdOkRect);
                    ShowMouse();
                    PhoneEdFlag = sel;
                } else if (sel == 5) {
                    ShowHelp(555);
                    goto dispatch;
                }
                break;
            case 15:
                sel = Choose(win->x + 269, win->y + 138, 6, TermDefaultPtr2,
                             PhoneEdTxtDialingSuffix, PhoneEdFlag2, 556);
                if (sel >= 0 && sel < 4) {
                    *(char far * *)&PhoneEdOkPtr[btn * 56] =
                        MenuLabel305Ptr2[sel];
                    HideMouse();
                    ShowButton(win, btn, PhoneEdOkRect);
                    ShowMouse();
                    PhoneEdFlag2 = sel;
                } else if (sel == 5) {
                    ShowHelp(556);
                    goto dispatch;
                }
                break;
            }
        }
    }
close_dlg:
    CloseWindow(win);
    if (!canceled)
        PutEntry(entry);
    return !canceled;
}
