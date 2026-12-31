/* Save the covered screen in four strips. */

extern char GraphLeft[];  /* Graph left shared across routines */
extern char GraphTop[];  /* Graph top shared across routines */
extern char GraphRight[];  /* Graph right shared across routines */
extern char GraphBottom[];  /* Graph bottom shared across routines */
extern char VarTxtErrorWritingTempFi[];  /* Display text for SaveWindow */
extern char SaveWindowData[];  /* Referenced by SaveWindow */
extern int WorkBuf, WorkSeg;  /* Used together in ClearLink */
extern int far close();
extern int far open();
extern int far unlink();
extern int far GetImage();
extern int far HideMouse();
extern int far write();
extern int far Message();

/* Save the covered screen in four strips. Uses Message and HideMouse. */
int far SaveWindow(char far *window)
{
    int strip, handle;  /* Strip, Result from open */
    int left;  /* Passed to GetImage */
    int right;  /* Right */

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
