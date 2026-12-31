/* Open and paint the file transfer status window. */

#include <dos.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int x, y, width, height;
} Window;

extern char far *HostBuffer;
extern int TransferCount, TransferCountHi;
extern int FilePos, FilePosHi;
extern int FileSize, FileSizeHi;
extern int StartTime, StartTimeHi;
extern int LastTime, LastTimeHi;
extern int XferwinValue3, XferwinValue4, XferFrame;
extern char TransferFmtSS[], TransferTxtColon[];
extern char TransferTxtPressEscAbortTran[];
extern Window far *XferWindow;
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

void far TransferLabels() {}

Window far *far TransferWindow(char far *proto, char far *mode,
                               int sending, int framed)
{
    Window far *win;
    int tw, left, width, top, height;
    char title[128];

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
