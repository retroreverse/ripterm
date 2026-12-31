/* Next item. */

extern char MenuCount[];
extern char MenuItems[];

int far FirstItem() { }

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
