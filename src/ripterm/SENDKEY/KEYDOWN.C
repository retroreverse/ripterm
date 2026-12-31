/* Key down. */

extern char SeqB[];  /* Referenced by KeyDown */

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key down. Calls SendKeys. */
void far KeyDown(void)
{
    SendKeys(SeqB);
}
