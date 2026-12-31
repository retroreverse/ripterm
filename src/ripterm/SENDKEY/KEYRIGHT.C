/* Key right. */

extern char SeqC[];

int far SendKeys() { }

void far KeyRight(void)
{
    SendKeys(SeqC);
}
