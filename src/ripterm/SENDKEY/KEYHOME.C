/* Key home. */

extern char SeqH[];

int far SendKeys() { }

void far KeyHome(void)
{
    SendKeys(SeqH);
}
