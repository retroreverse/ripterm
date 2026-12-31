/* Hide window. */

extern int far ZoomBox();
extern int far ShowMouse();
extern int far HideMouse();
extern int far RestorePanes();

/* Hide window. Uses HideMouse and ShowMouse. */
void far HideWindow(char far *window)
{
    HideMouse();
    if (!((*(int far *)(window + 60)) & 2)) {
        RestorePanes(window);
    }
    if ((*(int far *)(window + 60)) & 1) {
        ZoomBox((*(long far *)(window + 56)), (*(long far *)(window + 56)),
            (*(long far *)window), ((*(int far *)window) + (*(int far
            *)(window + 4))) - 1, ((*(int far *)(window + 2)) + (*(int far
            *)(window + 6))) - 1, 0);
    }
    ShowMouse();
}
