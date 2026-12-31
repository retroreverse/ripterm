/* Key download. */

extern char Vt102;
extern char SeqG[];
extern int far Download();

int far SendKeys() { }

void far KeyDownload(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqG);
    } else {
        Download();
    }
}
