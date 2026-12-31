/* Draw status. */

extern char StatusFlag2;
extern char CursorRow;
extern char TextTop;
extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern int StatusCovered;
extern int StatusValue;
extern int StatusVisible;
extern int DrawStatusValue;
extern int MouseEnabled;
extern int MaxY;
extern int MaxX;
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

int far SaveStatus() { }
int far CoverStatus() { }
int far FrameStatus() { }
int far StatusText() { }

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
