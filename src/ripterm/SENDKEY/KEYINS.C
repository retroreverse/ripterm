/* Key ins. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SpecialKey;  /* Special key shared across routines */
extern char InsertSequence[];  /* Shared by KeyEscL and KeyIns */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Insert key. Calls SendKeys. */
void far KeyIns(void)
{
    if (Vt102 != 0) {
        SendKeys(InsertSequence);
    } else {
        SpecialKey = 1;
    }
}
