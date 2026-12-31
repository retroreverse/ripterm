/* Dial message. */

extern int DialY;  /* Dial y shared across routines */
extern int DialX;  /* Dial x shared across routines */

/* Local call target for BCC. The object joiner resolves DialText in its own module. */
int far DialText() { }

/* Handle dial message. Calls DialText. */
void far DialMessage(long text)
{
    DialText(DialX + 88, DialY + 72, DialX + 475, DialY + 84, text);
}
