/* Key esc l. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char InsertSequence[];  /* Shared by KeyEscL and KeyIns */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key escape l. Calls SendKeys. */
void far KeyEscL(void)
{
    if (Vt102 != 0) {
        SendKeys(InsertSequence);
    } else {
        SpecialKey = 1;
    }
}
