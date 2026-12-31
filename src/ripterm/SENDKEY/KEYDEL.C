/* Key del. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char DeleteSequence[];  /* Referenced by KeyDel */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key del. Calls SendKeys. */
void far KeyDel(void)
{
    if (Vt102 != 0) {
        SendKeys(DeleteSequence);
    } else {
        SpecialKey = 1;
    }
}
