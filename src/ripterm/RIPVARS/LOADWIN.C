/* Load window. */

extern char GraphLeft[];  /* Graph left shared across routines */
extern char GraphTop[];  /* Graph top shared across routines */
extern char GraphRight[];  /* Graph right shared across routines */
extern char GraphBottom[];  /* Graph bottom shared across routines */
extern char VarTxtErrorReadingWindow[];  /* Display text for LoadWindow */
extern long WorkBuf;  /* Working buffer used by AboutPanel */
extern int far close();
extern int far open();
extern int far putimage();
extern int far HideMouse();
extern int far read();
extern int far Message();

/* Load window. Calls Message and HideMouse. */
int far LoadWindow(char far *window)
{
    int value, j;  /* Result from open */

    if (!(*(signed char far *)(window + 62)) || (value = open(window + 62,
        -32767)) == (-1)) {
        return 0;
    }
    if ((read(value, GraphLeft, 2)) != 2 || (read(value, GraphTop, 2)) != 2
        || (read(value, GraphRight, 2)) != 2 || (read(value, GraphBottom, 2))
        != 2) {
    doMessage:;
        Message(-1, VarTxtErrorReadingWindow);
        HideMouse();
        close(value);
        return 0;
    }
    j = 0;
    do {
        if ((read(value, WorkBuf, (*(int far *)(window + (j << 1) + 48)))) !=
            (*(int far *)(window + (j << 1) + 48))) {
            goto doMessage;
        }
        putimage((*(int far *)window), (*(int far *)(window + (j << 2) + 32)),
            WorkBuf, 0);
        j++;
    } while (j < 4);
    close(value);
    return 1;
}
