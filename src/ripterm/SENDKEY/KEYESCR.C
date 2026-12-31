/* Key esc r. */

extern char Vt102;
extern char SpecialKey;
extern char SeqR[];

int far SendKeys() { }

void far KeyEscR(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqR);
    } else {
        SpecialKey = 1;
    }
}
