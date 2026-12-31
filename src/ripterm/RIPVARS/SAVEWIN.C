/* Save the covered screen in four strips. */

extern char GraphLeft[];
extern char GraphTop[];
extern char GraphRight[];
extern char GraphBottom[];
extern char VarTxtErrorWritingTempFi[];
extern char SaveWindowData[];
extern int WorkBuf, WorkSeg;
extern int far close();
extern int far open();
extern int far unlink();
extern int far GetImage();
extern int far HideMouse();
extern int far write();
extern int far Message();

int far SaveWindow(char far *window)
{
    int strip, handle;
    int left;
    int right;

    left = (*(int far *)window);
    right = ((*(int far *)window) + (*(int far *)(window + 4))) - 1;
    if ((handle = open(window + 62, -31998, 384)) == -1) {
        (*(char far *)(window + 62)) = 0;
        return 0;
    }
    if ((write(handle, GraphLeft, 2)) != 2 ||
        (write(handle, GraphTop, 2)) != 2 ||
        (write(handle, GraphRight, 2)) != 2 ||
        (write(handle, GraphBottom, 2)) != 2) {
        Message(-1, VarTxtErrorWritingTempFi);
    } else {
        strip = 0;
    saveStrip:
        GetImage(left, (*(int far *)(window + (strip << 2) + 32)), right,
                 (*(int far *)(window + (strip << 2) + 34)), WorkBuf, WorkSeg);
        if ((write(handle, WorkBuf, WorkSeg,
                   (*(int far *)(window + (strip << 1) + 48)))) ==
            (*(int far *)(window + (strip << 1) + 48))) {
            goto nextStrip;
        }
        Message(-1, SaveWindowData, strip);
    }
    HideMouse();
    close(handle);
    (*(char far *)(window + 62)) = 0;
    unlink(window + 62);
    return 0;
nextStrip:
    strip++;
    if (strip < 4) {
        goto saveStrip;
    }
    close(handle);
    return 1;
}
