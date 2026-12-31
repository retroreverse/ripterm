/* Key esc u. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char SeqU[];  /* Referenced by KeyEscU */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key escape u. Calls SendKeys. */
void far KeyEscU(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqU);
    } else {
        SpecialKey = 1;
    }
}
