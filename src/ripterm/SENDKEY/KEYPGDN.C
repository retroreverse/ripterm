/* Key pg dn. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char PgDnSequence[];  /* Referenced by KeyPgDn */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key pg dn. Calls SendKeys. */
void far KeyPgDn(void)
{
    if (Vt102 != 0) {
        SendKeys(PgDnSequence);
    } else {
        SpecialKey = 1;
    }
}
