/* Track and execute a RIP button click. */

#include <string.h>

#pragma option -a-

typedef struct {
    int x1, y1, x2, y2;  /* Left coordinate, Top coordinate, Right coordinate, Bottom coordinate */
    int pad1[2];  /* Layout padding */
    int reset;  /* Reset */
    unsigned char flash;  /* Flash */
    char pad2[4];  /* Layout padding */
    char far *cmd;  /* Command */
    char pad3[34];  /* Layout padding */
    int flags;  /* Option bits */
    char pad4[13];  /* Layout padding */
} RipButton;

#pragma option -a.

extern RipButton far *Buttons;  /* Buttons shared across routines */
extern int ViewLeft, ViewTop, ViewRight, ViewBottom;  /* Used together in AutoZmodem */
extern char MousebtnTxtRmf[], MousebtnTxtText[], MousebtnTxtApp[];  /* Used together in ClickButton */
extern char MousebtnTxtReset[], MousebtnTxtMkill[];  /* Used together in ClickButton */
extern int MaxY, MaxX;  /* Used together in AsciiStatus */
extern char far *far FindNoCase();
extern char far *far GetMemory();
extern void far ButtonCommand();
extern void far ResetScreen();
extern void far ZoomBox();
extern void far ShowMouse();
extern void far HideMouse();
extern void far farfree();
extern void far setviewport();

/* Local call target for BCC. The object joiner resolves TrackButton in its own module. */
void far TrackButton() {}
/* Local call target for BCC. The object joiner resolves FlashButton in its own module. */
void far FlashButton() {}

/* Track and execute a RIP button click. Uses TrackButton and ResetScreen. */
int far ClickButton(int index, int press)
{
    char far *cmd;  /* Passed to FindNoCase */
    char far *copy;  /* Result from GetMemory */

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
