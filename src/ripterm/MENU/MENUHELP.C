/* Menu help. */

extern char MenuItems[];  /* Menu items shared across routines */
extern char KeyHandlers[];  /* Shared by MenuHelp and Terminal */
extern char KeyUpFlags[];  /* Referenced by MenuHelp */
extern char MenuHelpTable[];  /* Referenced by MenuHelp */
extern char MenuTxtNoHelpMessageAvail[];  /* Display text for MenuHelp */
extern int far Message();
extern int far ShowHelp();

/* Handle menu help. Calls ShowHelp and Message. */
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
