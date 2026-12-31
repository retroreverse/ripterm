/* Key pg dn. */

extern char Vt102;
extern char SpecialKey;
extern char PgDnSequence[];

int far SendKeys() { }

void far KeyPgDn(void)
{
    if (Vt102 != 0) {
        SendKeys(PgDnSequence);
    } else {
        SpecialKey = 1;
    }
}
