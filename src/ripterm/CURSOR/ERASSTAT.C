/* Erase status. */

extern int StatusVisible;
extern int far CoverStatus();
extern int far ShowMouse();
extern int far HideMouse();

void far EraseStatus(void)
{
    HideMouse();
    if (StatusVisible) {
        CoverStatus();
    }
    ShowMouse();
}
