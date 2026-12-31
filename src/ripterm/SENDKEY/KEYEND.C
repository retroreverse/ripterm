/* Key end. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SeqF[];  /* Referenced by KeyEnd */
extern char SeqK[];  /* Referenced by KeyEnd */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* End key. Calls SendKeys. */
void far KeyEnd(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqF);
        return;
    }
    SendKeys(SeqK);
}
