/* Display and run the ASCII upload settings dialog. */

#include <bios.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int x, y, width, height;
} Window;

extern char LineDelayText[], CharDelayText[];
extern char AsciioptOkRect[];
extern char AsciioptTxtAsciiSettings[];
extern char AsciioptTxtAsciiUploadSettin[];
extern char AsciioptTxtEnterValueFrom099[];
extern long PaneSize;
extern char AsciioptBuf2[], AsciioptBuf[];
extern void far DrawStatus();
extern void far RaisedBox();
extern void far KeyClick();
extern int far GetMouse();
extern void far ShowMouse();
extern void far HideMouse();
extern void far line();
extern void far Message();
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
extern int far textwidth();

void far GetDelays() {}
void far PutDelays() {}

void far EditDelays(void)
{
    Window far *win;
    int mx, my;
    char far *title;
    int scan, key, btn;

    GetDelays();
    if ((win = OpenWindow(100, 60, 400, 155, 7, 7, 13)) == NULL) {
        LowMemory(PaneSize, AsciioptTxtAsciiSettings);
        return;
    }
    HideMouse();
    scan = textwidth(title = AsciioptTxtAsciiUploadSettin);
    settextstyle(0, 0, 1);
    settextjustify(0, 2);
    setcolor(0);
    outtextxy(win->x + (400 - scan) / 2, win->y + 12, title);
    setcolor(14);
    outtextxy(win->x + (400 - scan) / 2 - 1, win->y + 11, title);
    RaisedBox(win->x + 10, win->y + 8, win->x + win->width - 10,
              win->y + win->height - 9);
    setcolor(8);
    line(111, 82, 489, 82);
    setcolor(15);
    line(111, 83, 489, 83);
    ShowButtons(win, 8, AsciioptOkRect);
    ShowMouse();
    for (;;) {
        while (!(GetMouse(&mx, &my) & 1)) {
            if (bioskey(1)) {
                key = bioskey(0);
                scan = (key >> 8) & 0xff;
                key &= 0xff;
                key = toupper(key);
                if (key == 27) {
                    scan = 1;
                    goto exit_dlg;
                }
                if (scan) {
                    switch (scan) {
                    case 0x18:
                    case 0x1c:
                        btn = 0;
                        break;
                    case 0x2e:
                        btn = 1;
                        break;
                    case 0x26:
                        btn = 2;
                        break;
                    case 0x1e:
                        btn = 3;
                        break;
                    case 0x23:
                    case 0x3b:
                        btn = 6;
                        break;
                    case 0x30:
                        btn = 7;
                        break;
                    default:
                        KeyClick();
                        continue;
                    }
                    ButtonRect(btn, win->x, win->y,
                               win->x + win->width - 1,
                               win->y + win->height - 1,
                               &mx, &my, AsciioptOkRect);
                    break;
                }
                KeyClick();
            }
        }
        btn = DoDialog(win, mx, my, 8, AsciioptOkRect);
        if (btn >= 0) {
            switch (btn) {
            case 0:
                scan = 0;
                PutDelays();
                goto exit_dlg;
            case 1:
                scan = 1;
                goto exit_dlg;
            case 2:
                btn = (int)atol(LineDelayText);
                if (btn < 0 || btn > 999) {
                    Message(-1, AsciioptTxtEnterValueFrom099);
                    strcpy(LineDelayText, AsciioptBuf);
                    HideMouse();
                    ShowButton(win, 2, AsciioptOkRect);
                    ShowMouse();
                } else {
                    strcpy(AsciioptBuf, LineDelayText);
                }
                break;
            case 3:
                btn = (int)atol(CharDelayText);
                if (btn < 0 || btn > 999) {
                    Message(-1, AsciioptTxtEnterValueFrom099);
                    strcpy(CharDelayText, AsciioptBuf2);
                    HideMouse();
                    ShowButton(win, 3, AsciioptOkRect);
                    ShowMouse();
                } else {
                    strcpy(AsciioptBuf2, CharDelayText);
                }
                break;
            case 6:
                ShowHelp(223);
                break;
            }
        }
    }
exit_dlg:
    if (!scan)
        PutDelays();
    CloseWindow(win);
    HideMouse();
    DrawStatus();
    ShowMouse();
}
