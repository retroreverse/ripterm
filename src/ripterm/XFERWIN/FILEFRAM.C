/* File frame. */

extern int XferFrame;  /* Transfer frame shared across routines */
extern int far DrawFrame();

/* Local call target for BCC. The object joiner resolves RaisedBox in its own module. */
int far RaisedBox() { }

/* Handle file frame. Calls DrawFrame and RaisedBox. */
void far FileFrame(char far *window)
{
    if (XferFrame) {
        DrawFrame((*(int far *)window) + 20, ((*(int far *)(window + 2)) +
            (*(int far *)(window + 6))) - 31, ((*(int far *)window) + (*(int
            far *)(window + 4))) - 21, ((*(int far *)(window + 2)) + (*(int
            far *)(window + 6))) - 16, 2, 2);
        RaisedBox((*(int far *)window) + 22, ((*(int far *)(window + 2)) +
            (*(int far *)(window + 6))) - 30, ((*(int far *)window) + (*(int
            far *)(window + 4))) - 23, ((*(int far *)(window + 2)) + (*(int
            far *)(window + 6))) - 17);
    }
}
