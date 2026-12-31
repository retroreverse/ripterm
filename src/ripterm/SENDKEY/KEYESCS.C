/* Key esc s. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char SeqS[];  /* Referenced by KeyEscS */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key escape s. Calls SendKeys. */
void far KeyEscS(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqS);
    } else {
        SpecialKey = 1;
    }
}
