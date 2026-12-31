/* Key up. */

extern char SeqA[];

int far SendKeys() { }

void far KeyUp(void)
{
    SendKeys(SeqA);
}
