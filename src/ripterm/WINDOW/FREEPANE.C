/* Free panes. */

extern int far farfree();

/* Free panes. Calls farfree. */
void far FreePanes(char far *window)
{
    int i;

    i = 0;
    do {
        if ((*(long far *)(window + (i << 2) + 16))) {
            farfree((*(long far *)(window + (i << 2) + 16)));
            (*(long far *)(window + (i << 2) + 16)) = 0L;
        }
        i++;
    } while (i < 4);
}
