/* Move icons. */

extern char MovedataTxtText[];
extern char MovedataTxtIcn[];
extern char MovedataTxtMsk[];
extern char MovedataTxtHic[];
extern char MovedataTxtPressAnyKeyContin[];
extern char MovedataValue3[];
extern long MovedataValue2;
extern int far bioskey();
extern int far cprintf();
extern int far findfirst();
extern int far findnext();
extern int far textcolor();

int far MoveIcon() { }

void far MoveIcons(void)
{
    int value;
    char buf[14];
    char buf2[30];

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
