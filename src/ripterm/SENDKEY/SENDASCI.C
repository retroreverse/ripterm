/* Send ASCII. */

extern char SendkeyFmtC[];
extern long far Format();

int far SendKeys() { }

void far SendAscii(void)
{
    SendKeys(Format(SendkeyFmtC, 127));
}
