/* Key left. */

extern char SeqD[];

int far SendKeys() { }

void far KeyLeft(void)
{
    SendKeys(SeqD);
}
