/* Key esc s. */

extern char Vt102;
extern char SpecialKey;
extern char SeqS[];

int far SendKeys() { }

void far KeyEscS(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqS);
    } else {
        SpecialKey = 1;
    }
}
