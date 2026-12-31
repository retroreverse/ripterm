/* Key esc p. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char SeqP[];  /* Referenced by KeyEscP */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key escape p. Calls SendKeys. */
void far KeyEscP(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqP);
    } else {
        SpecialKey = 1;
    }
}
