/* Key esc t. */

extern char Vt102;
extern char SpecialKey;
extern char SeqT[];

int far SendKeys() { }

void far KeyEscT(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqT);
    } else {
        SpecialKey = 1;
    }
}
