/* Size panes. */

extern long PaneSize;  /* Pane size shared across routines */
extern int far imagesize();

/* Determine the size panes. Calls imagesize. */
int far SizePanes(char far *window)
{
    int i;

    PaneSize = 0L;
    i = 0;
    do {
        (*(int far *)(window + (i << 1) + 48)) = imagesize((*(int far
            *)window), (*(int far *)(window + (i << 2) + 32)), ((*(int far
            *)window) + (*(int far *)(window + 4))) - 1, (*(int far *)(window
            + (i << 2) + 34)));
        PaneSize += (long)(unsigned)(*(int far *)(window + (i << 1) + 48));
        if ((*(int far *)(window + (i << 1) + 48)) == (-1)) {
            return 0;
        }
        i++;
    } while (i < 4);
    return 1;
}
