/* Key pg up. */

extern char Vt102;
extern char SpecialKey;
extern char PgUpSequence[];

int far SendKeys() { }

void far KeyPgUp(void)
{
    if (Vt102 != 0) {
        SendKeys(PgUpSequence);
    } else {
        SpecialKey = 1;
    }
}
