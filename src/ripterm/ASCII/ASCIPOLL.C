/* ASCII poll. */

extern char far *ComPort;  /* Com port shared across routines */
extern int RipFile;  /* RIP file shared across routines */
extern int far ShowCaret();
extern int far TermChar(char);
extern int far RipInput(char);

/* Poll ASCII. Uses RipInput and ShowCaret. */
int far AsciiPoll(void)
{
    int i;
    int temp;

    i = 0;
    if ((temp = ((int (far *)())(*(long far *)(ComPort + 18)))(ComPort)) > 0) {
        if (!(RipInput((*(char *)(char *)&temp)))) {
            if (!RipFile || temp != 10) {
                TermChar((*(char *)(char *)&temp));
            }
            RipFile = 0;
        }
        i = 1;
        ShowCaret();
    }
    return i;
}
