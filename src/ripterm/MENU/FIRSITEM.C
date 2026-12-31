/* First item. */

extern char MenuCount[];  /* Menu count shared across routines */
extern char MenuItems[];  /* Menu items shared across routines */

/* Determine the first item. Called by KeyMenuBar and NextItem. */
int far FirstItem(int menu)
{
    int i;

    i = 0;
    while ((*(int *)&MenuCount[menu * 34]) > i) {
        if (!(*(int far *)((*(char far * *)&MenuItems[menu * 34]) + (i * 12)
            + 4))) {
            return i;
        }
        i++;
    }
    return -1;
}
