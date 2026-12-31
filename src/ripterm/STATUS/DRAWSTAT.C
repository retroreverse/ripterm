/* Draw status. */

extern char StatusFlag2;  /* Shared by InitTerminal and DrawStatus */
extern char CursorRow;  /* Cursor row shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern int StatusCovered;  /* Status covered shared across routines */
extern int StatusValue;  /* Status value shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern int DrawStatusValue;  /* Referenced by DrawStatus */
extern int MouseEnabled;  /* Mouse enabled shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far bar();
extern int far setfillstyle();
extern int far setlinestyle();
extern int far setviewport();
extern int far setwritemode();
extern int far ScreenY();
extern int far ShowCaret();
extern int far HideCaret();
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves SaveStatus in its own module. */
int far SaveStatus() { }
/* Local call target for BCC. The object joiner resolves CoverStatus in its own module. */
int far CoverStatus() { }
/* Local call target for BCC. The object joiner resolves FrameStatus in its own module. */
int far FrameStatus() { }
/* Local call target for BCC. The object joiner resolves StatusText in its own module. */
int far StatusText() { }

/* Draw status. Uses HideMouse and ShowMouse. */
void far DrawStatus(void)
{
    HideMouse();
    MouseEnabled = 0;
    if (StatusFlag2 == 0) {
        if (StatusVisible) {
            if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight !=
                MaxX) {
                setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
                    (ViewBottom = MaxY), 1);
            }
            if ((ScreenY(CursorRow, TextTop)) >= (MaxY - 13)) {
                HideCaret();
                CursorRow--;
                if (CursorRow <= 0) {
                    CursorRow = 1;
                } else {
                    setfillstyle(1, 0);
                    bar(0, MaxY - 13, MaxX, MaxY);
                }
                ShowCaret();
            }
            setwritemode(0);
            setlinestyle(0, 0, 1);
            StatusValue = 1;
            SaveStatus(DrawStatusValue);
            FrameStatus();
            StatusCovered = 0;
            DrawStatusValue = 0;
            StatusText();
        } else {
            CoverStatus();
        }
        MouseEnabled = 1;
        ShowMouse();
    }
}
