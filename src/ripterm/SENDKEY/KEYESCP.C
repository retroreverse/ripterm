/* Key esc p. */

extern char Vt102;
extern char SpecialKey;
extern char SeqP[];

int far SendKeys() { }

void far KeyEscP(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqP);
    } else {
        SpecialKey = 1;
    }
}
