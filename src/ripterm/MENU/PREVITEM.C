/* Prev item. */

extern char MenuItems[];

int far LastItem() { }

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
