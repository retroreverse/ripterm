/* Key esc q. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char SeqQ[];  /* Referenced by KeyEscQ */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key escape q. Calls SendKeys. */
void far KeyEscQ(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqQ);
    } else {
        SpecialKey = 1;
    }
}
