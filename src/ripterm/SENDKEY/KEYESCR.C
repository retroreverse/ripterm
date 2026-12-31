/* Key esc r. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char SeqR[];  /* Referenced by KeyEscR */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key escape r. Calls SendKeys. */
void far KeyEscR(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqR);
    } else {
        SpecialKey = 1;
    }
}
