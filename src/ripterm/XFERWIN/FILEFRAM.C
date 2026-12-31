/* File frame. */

extern int XferFrame;
extern int far DrawFrame();

int far RaisedBox() { }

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
