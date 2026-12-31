/* Display the RIPterm About box and color customizer. */

#include <bios.h>
#include <stdio.h>

typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
} Window;

extern char far *Version;  /* Version shared across routines */
extern char AboutFlag, AboutFlag2, AboutFlag3, TermTxtBackspace2;  /* Used together in AboutBox */
extern char far *MessageBuf;  /* Working buffer used by AboutPanel */
extern char far *HostBuffer;  /* Host buffer shared across routines */
extern char AboutOkRect[];  /* Referenced by AboutBox */
extern char far *AboutRedPtr;  /* Referenced by AboutBox */
extern char AboutTxtAboutBox[], AboutFmtSoftwareDateS[];  /* Used together in AboutBox */
extern char AboutTxtJul151993[], AboutTxtRip[], AboutTxtTerm[];  /* Used together in AboutBox */
extern char AboutFmtVS[], AboutTxtCrew[];  /* Used together in AboutBox */
extern long PaneSize;  /* Pane size shared across routines */
extern void far bar();
extern void far RaisedBox();
extern void far KeyClick();
extern void far ApplyPen();
extern int far GetMouse();
extern void far ShowMouse();
extern void far HideMouse();
extern void far line();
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
extern void far setfillstyle();
extern void far settextjustify();
extern void far settextstyle();

/* Local call target for BCC. The object joiner resolves AboutPanel in its own module. */
void far AboutPanel() {}

/* Display the RIPterm About box and color customizer. Uses OpenWindow and ApplyPen. */
void far AboutBox(void)
{
    Window far *win;  /* Result from OpenWindow */
    int mx, my, shifts, titleX;  /* Passed to GetMouse, My, Result from bioskey, Title x */
    int c1, c2, c3, c4;
    int key, centerX, scan;  /* Result from bioskey, Center x, Result from DoDialog */

    c1 = AboutFlag;
    c2 = AboutFlag2;
    c3 = AboutFlag3;
    c4 = TermTxtBackspace2;
    if ((win = OpenWindow(70, 19, 500, 288, 7, 7, 13)) == NULL) {
        LowMemory(PaneSize, AboutTxtAboutBox);
        return;
    }
    HideMouse();
    centerX = win->x + win->width / 2;
    titleX = centerX - 30;
    RaisedBox(win->x + 13, win->y + 10, win->x + win->width - 13,
              win->y + win->height - 11);
    settextstyle(1, 0, 4);
    settextjustify(0, 2);
    sprintf(MessageBuf, AboutFmtSoftwareDateS, AboutTxtJul151993);
    setcolor(0);
    outtextxy(titleX - 100, win->y + 6, AboutTxtRip);
    setcolor(14);
    outtextxy(titleX - 101, win->y + 5, AboutTxtRip);
    settextstyle(7, 0, 3);
    setcolor(0);
    outtextxy(titleX - 50, win->y + 14, AboutTxtTerm);
    setcolor(14);
    outtextxy(titleX - 51, win->y + 13, AboutTxtTerm);
    settextstyle(1, 0, 4);
    sprintf(HostBuffer, AboutFmtVS, Version);
    setcolor(0);
    outtextxy(titleX + 26, win->y + 6, HostBuffer);
    setcolor(14);
    outtextxy(titleX + 25, win->y + 5, HostBuffer);
    settextjustify(1, 2);
    setcolor(8);
    line(84, 61, 556, 61);
    setcolor(15);
    line(84, 62, 556, 62);
    RaisedBox(win->x + 36, win->y + 54, win->x + win->width - 34,
              win->y + 231);
    setfillstyle(1, 0);
    AboutPanel(win, c1, c2, c3, c4, centerX, 0);
    ShowButtons(win, 2, AboutOkRect);
    ShowMouse();
    for (;;) {
        while (!(GetMouse(&mx, &my) & 1)) {
            key = bioskey(1);
            shifts = bioskey(2);
            scan = (key >> 8) & 0xff;
            key &= 0xff;
            if (key == 27) {
                bioskey(0);
                goto exit_about;
            }
            if (key == ' ') {
                bioskey(0);
                HideMouse();
                AboutPanel(win, c1, c2, c3, c4, centerX, 0);
                setfillstyle(1, 7);
                bar(win->x + 20, win->y + win->height - 56,
                    win->x + 400, win->y + win->height - 45);
                ShowMouse();
                continue;
            }
            if (scan == 0x1c || scan == 0x23 || scan == 0x18 ||
                (!key && scan) || (scan && (shifts & 8))) {
                switch (scan) {
                case 63:
                    *(char far * *)((char *)&AboutRedPtr + 2) = AboutTxtCrew;
                    bioskey(0);
                    if (++c1 > 15)
                        c1 = 0;
                    HideMouse();
                    AboutPanel(win, c1, c2, c3, c4, centerX, 1);
                    ShowButton(win, 2, AboutOkRect);
                    ShowMouse();
                    continue;
                case 88:
                    *(char far * *)((char *)&AboutRedPtr + 2) = AboutTxtCrew;
                    bioskey(0);
                    if (--c1 < 0)
                        c1 = 15;
                    HideMouse();
                    AboutPanel(win, c1, c2, c3, c4, centerX, 1);
                    ShowButton(win, 2, AboutOkRect);
                    ShowMouse();
                    continue;
                case 64:
                    *(char far * *)((char *)&AboutRedPtr + 2) = AboutTxtCrew;
                    bioskey(0);
                    if (++c2 > 15)
                        c2 = 0;
                    HideMouse();
                    AboutPanel(win, c1, c2, c3, c4, centerX, 1);
                    ShowButton(win, 2, AboutOkRect);
                    ShowMouse();
                    continue;
                case 89:
                    *(char far * *)((char *)&AboutRedPtr + 2) = AboutTxtCrew;
                    bioskey(0);
                    if (--c2 < 0)
                        c2 = 15;
                    HideMouse();
                    AboutPanel(win, c1, c2, c3, c4, centerX, 1);
                    ShowButton(win, 2, AboutOkRect);
                    ShowMouse();
                    continue;
                case 65:
                    *(char far * *)((char *)&AboutRedPtr + 2) = AboutTxtCrew;
                    bioskey(0);
                    if (++c3 > 15)
                        c3 = 0;
                    HideMouse();
                    AboutPanel(win, c1, c2, c3, c4, centerX, 1);
                    ShowButton(win, 2, AboutOkRect);
                    ShowMouse();
                    continue;
                case 90:
                    *(char far * *)((char *)&AboutRedPtr + 2) = AboutTxtCrew;
                    bioskey(0);
                    if (--c3 < 0)
                        c3 = 15;
                    HideMouse();
                    AboutPanel(win, c1, c2, c3, c4, centerX, 1);
                    ShowButton(win, 2, AboutOkRect);
                    ShowMouse();
                    continue;
                case 66:
                    *(char far * *)((char *)&AboutRedPtr + 2) = AboutTxtCrew;
                    bioskey(0);
                    if (++c4 > 15)
                        c4 = 0;
                    HideMouse();
                    AboutPanel(win, c1, c2, c3, c4, centerX, 1);
                    ShowButton(win, 2, AboutOkRect);
                    ShowMouse();
                    continue;
                case 91:
                    *(char far * *)((char *)&AboutRedPtr + 2) = AboutTxtCrew;
                    bioskey(0);
                    if (--c4 < 0)
                        c4 = 15;
                    HideMouse();
                    AboutPanel(win, c1, c2, c3, c4, centerX, 1);
                    ShowButton(win, 2, AboutOkRect);
                    ShowMouse();
                    continue;
                case 24:
                case 28:
                    bioskey(0);
                    scan = 0;
                    break;
                case 35:
                case 59:
                    bioskey(0);
                    scan = 1;
                    break;
                default:
                    bioskey(0);
                    KeyClick();
                    continue;
                }
                ButtonRect(scan, win->x, win->y,
                           win->x + win->width - 1,
                           win->y + win->height - 1,
                           &mx, &my, AboutOkRect);
                break;
            }
            if (key) {
                bioskey(0);
                break;
            }
        }
        scan = DoDialog(win, mx, my, 2, AboutOkRect);
        if (scan >= 0) {
            switch (scan) {
            case 0:
                AboutFlag = c1;
                AboutFlag2 = c2;
                AboutFlag3 = c3;
                TermTxtBackspace2 = c4;
                goto exit_about;
            case 1:
                ShowHelp(574);
                break;
            }
        }
    }
exit_about:
    CloseWindow(win);
    ApplyPen();
}
