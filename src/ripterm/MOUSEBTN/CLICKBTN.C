/* Track and execute a RIP button click. */

#include <string.h>

#pragma option -a-

typedef struct {
    int x1, y1, x2, y2;
    int pad1[2];
    int reset;
    unsigned char flash;
    char pad2[4];
    char far *cmd;
    char pad3[34];
    int flags;
    char pad4[13];
} RipButton;

#pragma option -a.

extern RipButton far *Buttons;
extern int ViewLeft, ViewTop, ViewRight, ViewBottom;
extern char MousebtnTxtRmf[], MousebtnTxtText[], MousebtnTxtApp[];
extern char MousebtnTxtReset[], MousebtnTxtMkill[];
extern int MaxY, MaxX;
extern char far *far FindNoCase();
extern char far *far GetMemory();
extern void far ButtonCommand();
extern void far ResetScreen();
extern void far ZoomBox();
extern void far ShowMouse();
extern void far HideMouse();
extern void far farfree();
extern void far setviewport();

void far TrackButton() {}
void far FlashButton() {}

int far ClickButton(int index, int press)
{
    char far *cmd;
    char far *copy;

    copy = NULL;
    if (ViewBottom != MaxY || ViewTop != 0 || ViewLeft != 0 ||
        ViewRight != MaxX) {
        setviewport(ViewLeft = 0, ViewTop = 0, ViewRight = MaxX,
                    ViewBottom = MaxY, 1);
    }
    if (Buttons[index].flash == 0) {
        TrackButton(index);
    } else {
        FlashButton(index, press);
        if (Buttons[index].flags & 4) {
            HideMouse();
            ZoomBox(Buttons[index].x1, Buttons[index].y1,
                    Buttons[index].x2, Buttons[index].y2,
                    0, 0, MaxX, MaxY, 1);
            ShowMouse();
        }
    }
    if ((cmd = Buttons[index].cmd) != NULL) {
        if (FindNoCase(cmd, MousebtnTxtRmf) ||
            FindNoCase(cmd, MousebtnTxtText) ||
            FindNoCase(cmd, MousebtnTxtApp) ||
            FindNoCase(cmd, MousebtnTxtReset) ||
            FindNoCase(cmd, MousebtnTxtMkill)) {
            if ((copy = GetMemory(strlen(cmd) + 1)) != NULL) {
                strcpy(copy, cmd);
                cmd = copy;
            }
        }
        ButtonCommand(cmd, index);
    }
    if (Buttons[index].reset)
        ResetScreen();
    if (copy)
        farfree(copy);
    return 1;
}
