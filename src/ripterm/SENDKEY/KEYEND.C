/* Key end. */

extern char Vt102;
extern char SeqF[];
extern char SeqK[];

int far SendKeys() { }

void far KeyEnd(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqF);
        return;
    }
    SendKeys(SeqK);
}
