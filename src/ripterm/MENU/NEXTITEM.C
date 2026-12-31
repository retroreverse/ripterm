/* Next item. */

extern char MenuCount[];  /* Menu count shared across routines */
extern char MenuItems[];  /* Menu items shared across routines */

/* Local call target for BCC. The object joiner resolves FirstItem in its own module. */
int far FirstItem() { }

/* Determine the next item. Calls FirstItem. */
int far NextItem(int menu, int item)
{
    item = item + 1;
    while ((*(int *)&MenuCount[menu * 34]) > item) {
        if (!(*(int far *)((*(char far * *)&MenuItems[menu * 34]) + (item *
            12) + 4))) {
            return item;
        }
        item++;
    }
    return FirstItem(menu);
}
