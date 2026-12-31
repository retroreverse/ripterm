/* Menu help. */

extern char MenuItems[];
extern char KeyHandlers[];
extern char KeyUpFlags[];
extern char MenuHelpTable[];
extern char MenuTxtNoHelpMessageAvail[];
extern int far Message();
extern int far ShowHelp();

void far MenuHelp(int menu, int item, int flags)
{
    int i;

    if (flags) {
        if ((*(int far *)((*(char far * *)&MenuItems[menu * 34]) + (item *
            12) + 10)) != (-1)) {
            ShowHelp((*(int far *)((*(char far * *)&MenuItems[menu * 34]) +
                (item * 12) + 10)));
        } else {
            Message(-1, MenuTxtNoHelpMessageAvail);
        }
    } else {
        i = 0;
        do {
            if ((*(int *)&KeyUpFlags[i * 12]) == menu && (*(int
                *)&MenuHelpTable[i * 12]) == item) {
                ((int (far *)())(*(long *)&KeyHandlers[i * 12]))();
                break;
            }
            i++;
        } while (i < 64);
    }
}
