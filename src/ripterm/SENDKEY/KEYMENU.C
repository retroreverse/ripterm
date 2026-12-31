/* Key menu. */

extern char Vt102;  /* VT 102 shared across routines */
extern char SeqV[];  /* Referenced by KeyMenu */
extern int far KeyMenuBar();

/* Local call target for BCC. The object joiner resolves SendKeys in its own module. */
int far SendKeys() { }

/* Run the key menu. Calls SendKeys and KeyMenuBar. */
void far KeyMenu(void)
{
    if (Vt102 != 0) {
        SendKeys(SeqV);
    } else {
        KeyMenuBar();
    }
}
