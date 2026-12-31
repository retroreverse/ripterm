/* Key up. */

extern char SeqA[];  /* Referenced by KeyUp */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key up. Calls SendKeys. */
void far KeyUp(void)
{
    SendKeys(SeqA);
}
