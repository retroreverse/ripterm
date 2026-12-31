/* Key download. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SeqG[];  /* Referenced by KeyDownload */
extern int far Download();

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key download. Calls SendKeys and Download. */
void far KeyDownload(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqG);
    } else {
        Download();
    }
}
