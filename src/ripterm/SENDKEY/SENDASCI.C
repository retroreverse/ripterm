/* Send ASCII. */

extern char SendkeyFmtC[];  /* Format template for SendAscii */
extern long far Format();

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Send ASCII. Calls SendKeys and Format. */
void far SendAscii(void)
{
    SendKeys(Format(SendkeyFmtC, 127));
}
