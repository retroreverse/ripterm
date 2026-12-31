/* Last item. */

extern char MenuCount[];
extern char MenuItems[];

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
