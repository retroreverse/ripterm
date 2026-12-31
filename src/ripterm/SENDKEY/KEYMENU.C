/* Key menu. */

extern char Vt102;
extern char SeqV[];
extern int far KeyMenuBar();

int far SendKeys() { }

void far KeyMenu(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqV);
    } else {
        KeyMenuBar();
    }
}
