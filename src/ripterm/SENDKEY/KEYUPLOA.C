/* Key upload. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SeqI[];  /* Referenced by KeyUpload */
extern int far Upload();

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Handle key upload. Calls SendKeys and Upload. */
void far KeyUpload(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqI);
    } else {
        Upload();
    }
}
