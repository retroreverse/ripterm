/* Restore panes. */

extern int far putimage();

/* Local call target for BCC. The object joiner resolves ReadPanes in its own module. */
int far ReadPanes() { }

/* Restore panes. Calls ReadPanes. */
void far RestorePanes(char far *window)
{
    int i;

    if ((*(char far *)(window + 62)) != 0) {
        ReadPanes(window, 1);
    } else {
        i = 0;
        do {
            putimage((*(int far *)window), (*(int far *)(window + (i << 2) +
                32)), (*(long far *)(window + (i << 2) + 16)), 0);
            i++;
        } while (i < 4);
    }
}
