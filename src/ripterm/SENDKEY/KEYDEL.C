/* Key del. */

extern char Vt102;
extern char SpecialKey;
extern char DeleteSequence[];

int far SendKeys() { }

void far KeyDel(void)
{
    if (Vt102 != 0) {
        SendKeys(DeleteSequence);
    } else {
        SpecialKey = 1;
    }
}
