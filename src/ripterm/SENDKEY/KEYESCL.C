/* Key esc l. */

extern char Vt102;
extern char SpecialKey;
extern char InsertSequence[];

int far SendKeys() { }

void far KeyEscL(void)
{
    if (Vt102 != 0) {
        SendKeys(InsertSequence);
    } else {
        SpecialKey = 1;
    }
}
