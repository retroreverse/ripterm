/* Key upload. */

extern char Vt102;
extern char SeqI[];
extern int far Upload();

int far SendKeys() { }

void far KeyUpload(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqI);
    } else {
        Upload();
    }
}
