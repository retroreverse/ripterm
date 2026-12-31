/* Key right. */

extern char SeqC[];  /* Referenced by KeyRight */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key right. Calls SendKeys. */
void far KeyRight(void)
{
    SendKeys(SeqC);
}
