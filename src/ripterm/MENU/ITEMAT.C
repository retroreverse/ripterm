/* Item at. */

extern char MenuCount[];  /* Menu count shared across routines */
extern char MenuItems[];  /* Menu items shared across routines */
extern char DropLeft[];  /* Drop left shared across routines */
extern char DropTop[];  /* Drop top shared across routines */
extern char DropRight[];  /* Drop right shared across routines */
extern char DropBottom[];  /* Drop bottom shared across routines */
extern int MenuHeight;  /* Menu height shared across routines */

/* Determine the item at. Called by MouseMenu. */
int far ItemAt(int menu, int x, int y)
{
    if ((*(int *)&DropLeft[menu * 34]) > x || (*(int *)&DropRight[menu * 34])
        < x) {
        return -1;
    }
    if ((*(int *)&DropTop[menu * 34]) > y || (*(int *)&DropBottom[menu * 34])
        < y) {
        return -1;
    }
    y -= (*(int *)&DropTop[menu * 34]);
    if (y >= 1) {
        y--;
        y = y / (MenuHeight + 4);
        if ((*(int *)&MenuCount[menu * 34]) > y && !(*(int far *)((*(char far
            * *)&MenuItems[menu * 34]) + (y * 12) + 4))) {
            return y;
        }
    }
    return -2;
}
