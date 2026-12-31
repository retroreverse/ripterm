/* Open and paint the file transfer status window. */

#include <dos.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
} Window;

extern char far *HostBuffer;  /* Host buffer shared across routines */
extern int TransferCount, TransferCountHi;  /* Used together in TransferWindow */
extern int FilePos, FilePosHi;  /* Used together in ProgressBar */
extern int FileSize, FileSizeHi;  /* Used together in ProgressBar */
extern int StartTime, StartTimeHi;  /* Used together in ShowRate */
extern int LastTime, LastTimeHi;  /* Used together in ShowRate */
extern int XferwinValue3, XferwinValue4, XferFrame;  /* Used together in TransferWindow */
extern char TransferFmtSS[], TransferTxtColon[];  /* Used together in TransferWindow */
extern char TransferTxtPressEscAbortTran[];  /* Display text for TransferWindow */
extern Window far *XferWindow;  /* Transfer window shared across routines */
extern void far JustifyLeft();
extern void far SystemFace();
extern void far ColorText();
extern void far RaisedBox();
extern void far FileFrame();
extern void far ShowMouse();
extern void far HideMouse();
extern void far line();
extern Window far *far OpenWindow();
extern void far outtextxy();
extern void far setcolor();
extern int far textwidth();

/* Local call target for BCC. The object joiner resolves TransferLabels in its own module. */
void far TransferLabels() {}

/* Open and paint the file transfer status window. Uses OpenWindow and ShowMouse. */
Window far *far TransferWindow(char far *proto, char far *mode,
                               int sending, int framed)
{
    Window far *win;  /* Result from OpenWindow */
    int tw, left, width, top, height;  /* Result from textwidth, Passed to OpenWindow, Horizontal extent, Top, Vertical extent */
    char title[128];  /* Passed to sprintf */

    left = 96;
    top = 70;
    width = 431;
    height = 200;
    sprintf(title, TransferFmtSS, proto, mode);
    TransferCountHi = -1;
    TransferCount = -1;
    FilePosHi = -1;
    FilePos = -1;
    FileSizeHi = -1;
    FileSize = -1;
    XferwinValue3 = -1;
    StartTimeHi = -1;
    StartTime = -1;
    LastTimeHi = -1;
    LastTime = -1;
    XferwinValue4 = -1;
    strcpy(HostBuffer, TransferTxtColon);
    if (framed) {
        height += 25;
        top -= 12;
    }
    if ((XferWindow = win = OpenWindow(left, top, width, height,
                                       7, 7, 13)) == NULL)
        return NULL;
    HideMouse();
    RaisedBox(left + 9, top + 7, left + width - 10, top + height - 8);
    XferFrame = framed;
    if (framed)
        FileFrame(win);
    SystemFace();
    JustifyLeft();
    tw = textwidth(title);
    top = win->x + (width - tw) / 2;
    height = win->y + 13;
    ColorText(0, top, height, title);
    ColorText(14, top - 1, height - 1, title);
    setcolor(8);
    line(win->x + 9, win->y + 24, win->x + win->width - 10, win->y + 24);
    setcolor(15);
    line(win->x + 9, win->y + 25, win->x + win->width - 10, win->y + 25);
    TransferLabels(sending);
    setcolor(1);
    outtextxy(win->x + 99, XferWindow->y + 177,
              TransferTxtPressEscAbortTran);
    ShowMouse();
    return win;
}
