/* Key pg up. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char PgUpSequence[];  /* Referenced by KeyPgUp */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key pg up. Calls SendKeys. */
void far KeyPgUp(void)
{
    if (Vt102 != 0) {
        SendKeys(PgUpSequence);
    } else {
        SpecialKey = 1;
    }
}
