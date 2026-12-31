/* Erase status. */

extern int StatusVisible;  /* Status visible shared across routines */
extern int far CoverStatus();
extern int far ShowMouse();
extern int far HideMouse();

/* Erase status. Uses HideMouse and ShowMouse. */
void far EraseStatus(void)
{
    HideMouse();
    if (StatusVisible) {
        CoverStatus();
    }
    ShowMouse();
}
