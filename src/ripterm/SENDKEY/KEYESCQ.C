/* Key esc q. */

extern char Vt102;
extern char SpecialKey;
extern char SeqQ[];

int far SendKeys() { }

void far KeyEscQ(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqQ);
    } else {
        SpecialKey = 1;
    }
}
