/* Move icons. */

extern char MovedataTxtText[];  /* Display text for MoveFonts */
extern char MovedataTxtIcn[];  /* Display text for MoveIcons */
extern char MovedataTxtMsk[];  /* Display text for MoveIcons */
extern char MovedataTxtHic[];  /* Display text for MoveIcons */
extern char MovedataTxtPressAnyKeyContin[];  /* Display text for MoveFonts */
extern char MovedataValue3[];  /* Shared by MoveIcons and MoveIcon */
extern long MovedataValue2;  /* Referenced by MoveIcons */
extern int far bioskey();
extern int far cprintf();
extern int far findfirst();
extern int far findnext();
extern int far textcolor();

/* Local call target for BCC. The object joiner resolves MoveIcon in its own module. */
int far MoveIcon() { }

/* Move icons. Calls MoveIcon. */
void far MoveIcons(void)
{
    int value;  /* Result from findfirst */
    char buf[14];  /* Passed to MoveIcon */
    char buf2[30];  /* Passed to findnext */

    MovedataValue2 = 0L;
    (*(int *)MovedataValue3) = 0;
    value = findfirst(MovedataTxtIcn, buf2, 0);
    while (!value) {
        if (!(MoveIcon(buf))) {
            return;
        }
        value = findnext(buf2);
    }
    value = findfirst(MovedataTxtMsk, buf2, 0);
    while (!value) {
        if (!(MoveIcon(buf))) {
            return;
        }
        value = findnext(buf2);
    }
    value = findfirst(MovedataTxtHic, buf2, 0);
    while (!value) {
        if (!(MoveIcon(buf))) {
            return;
        }
        value = findnext(buf2);
    }
    if ((*(long *)MovedataValue3)) {
        textcolor(7);
        cprintf(MovedataTxtPressAnyKeyContin);
        do {
        } while (!(bioskey(1)));
        bioskey(0);
        cprintf(MovedataTxtText);
    }
    (*(long *)MovedataValue3) = 0L;
}
