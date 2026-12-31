/* Cover status. */

extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern int StatusCovered;  /* Status covered shared across routines */
extern int StatusValue;  /* Status value shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far setviewport();
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves RestoreStatus in its own module. */
int far RestoreStatus() { }

/* Handle cover status. Uses HideMouse and ShowMouse. */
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
