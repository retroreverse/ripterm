/* Move fonts. */

extern char MovedataTxtText[];
extern char MovedataTxtPressAnyKeyContin[];
extern char MovedataTxtChr[];
extern long MovedataValue4;
extern int MovedataValue;
extern int far bioskey();
extern int far cprintf();
extern int far findfirst();
extern int far findnext();
extern int far textcolor();

int far MoveFont() { }

void far MoveFonts(void)
{
    int value;
    char buf[14];
    char buf2[30];

    MovedataValue = 0;
    MovedataValue4 = 0L;
    value = findfirst(MovedataTxtChr, buf2, 0);
    while (!value) {
        if (!(MoveFont(buf))) {
            return;
        }
        value = findnext(buf2);
    }
    if (MovedataValue4) {
        textcolor(7);
        cprintf(MovedataTxtPressAnyKeyContin);
        do {
        } while (!(bioskey(1)));
        bioskey(0);
        cprintf(MovedataTxtText);
    }
    MovedataValue4 = 0L;
}
