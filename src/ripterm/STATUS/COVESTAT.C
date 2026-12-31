/* Cover status. */

extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern int StatusCovered;
extern int StatusValue;
extern int MaxY;
extern int MaxX;
extern int far setviewport();
extern int far ShowMouse();
extern int far HideMouse();

int far RestoreStatus() { }

void far CoverStatus(void)
{
    if (StatusValue && !StatusCovered) {
        if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
            setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
                (ViewBottom = MaxY), 1);
        }
        HideMouse();
        RestoreStatus();
        StatusCovered = 1;
        ShowMouse();
    }
}
