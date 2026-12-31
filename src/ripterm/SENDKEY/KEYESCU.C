/* Key esc u. */

extern char Vt102;
extern char SpecialKey;
extern char SeqU[];

int far SendKeys() { }

void far KeyEscU(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqU);
    } else {
        SpecialKey = 1;
    }
}
