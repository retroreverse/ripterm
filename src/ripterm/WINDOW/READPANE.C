/* Read panes. */

extern char WindowTxtErrorReadingWindow[];  /* Display text for ReadPanes */
extern long WorkBuf;  /* Working buffer used by AboutPanel */
extern int far close();
extern int far open();
extern int far putimage();
extern int far unlink();
extern int far HideMouse();
extern int far read();
extern int far Message();

/* Read panes. Calls Message and HideMouse. */
int far ReadPanes(char far *window, int remove)
{
    int i;
    int temp;

    if (!(*(signed char far *)(window + 62))) {
        return 0;
    }
    if ((temp = open(window + 62, -32767)) == (-1)) {
        if (remove) {
            unlink(window + 62);
        }
        return 0;
    }
    i = 0;
    do {
        if ((read(temp, WorkBuf, (*(int far *)(window + (i << 1) + 48)))) !=
            (*(int far *)(window + (i << 1) + 48))) {
            Message(-1, WindowTxtErrorReadingWindow);
            HideMouse();
            close(temp);
            if (remove) {
                unlink(window + 62);
            }
            return 0;
        }
        putimage((*(int far *)window), (*(int far *)(window + (i << 2) + 32)),
            WorkBuf, 0);
        i++;
    } while (i < 4);
    close(temp);
    if (remove) {
        unlink(window + 62);
    }
    return 1;
}
