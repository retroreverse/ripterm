/* Last item. */

extern char MenuCount[];  /* Menu count shared across routines */
extern char MenuItems[];  /* Menu items shared across routines */

/* Determine the last item. Called by KeyMenuBar and PrevItem. */
int far LastItem(int menu)
{
    int i;

    i = (*(int *)&MenuCount[menu * 34]) - 1;
    while (i >= 0) {
        if (!(*(int far *)((*(char far * *)&MenuItems[menu * 34]) + (i * 12)
            + 4))) {
            return i;
        }
        i--;
    }
    return -1;
}
