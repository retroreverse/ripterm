/* Key home. */

extern char SeqH[];  /* Referenced by KeyHome */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key home. Calls SendKeys. */
void far KeyHome(void)
{
    SendKeys(SeqH);
}
