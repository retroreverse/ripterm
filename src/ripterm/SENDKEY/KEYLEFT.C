/* Key left. */

extern char SeqD[];  /* Referenced by KeyLeft */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key left. Calls SendKeys. */
void far KeyLeft(void)
{
    SendKeys(SeqD);
}
