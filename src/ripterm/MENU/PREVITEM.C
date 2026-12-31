/* Prev item. */

extern char MenuItems[];  /* Menu items shared across routines */

/* Local call target for BCC. The object joiner resolves LastItem in its own module. */
int far LastItem() { }

/* Determine the previous item. Calls LastItem. */
int far PrevItem(int menu, int item)
{
    item = item - 1;
    while (item >= 0) {
        if (!(*(int far *)((*(char far * *)&MenuItems[menu * 34]) + (item *
            12) + 4))) {
            return item;
        }
        item--;
    }
    return LastItem(menu);
}
