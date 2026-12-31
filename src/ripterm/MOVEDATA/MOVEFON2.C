/* Move fonts. */

extern char MovedataTxtText[];  /* Display text for MoveFonts */
extern char MovedataTxtPressAnyKeyContin[];  /* Display text for MoveFonts */
extern char MovedataTxtChr[];  /* Display text for MoveFonts */
extern long MovedataValue4;  /* Shared by MoveFonts and MoveFont */
extern int MovedataValue;  /* Movedata value shared across routines */
extern int far bioskey();
extern int far cprintf();
extern int far findfirst();
extern int far findnext();
extern int far textcolor();

/* Local call target for BCC. The object joiner resolves MoveFont in its own module. */
int far MoveFont() { }

/* Move fonts. Calls MoveFont. */
void far MoveFonts(void)
{
    int value;  /* Result from findfirst */
    char buf[14];  /* Passed to MoveFont */
    char buf2[30];  /* Passed to findnext */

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
