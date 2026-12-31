/* Key esc t. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char SeqT[];  /* Referenced by KeyEscT */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key escape t. Calls SendKeys. */
void far KeyEscT(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqT);
    } else {
        SpecialKey = 1;
    }
}
