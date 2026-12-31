/* Key down. */

extern char SeqB[];

int far SendKeys() { }

void far KeyDown(void)
{
    SendKeys(SeqB);
}
