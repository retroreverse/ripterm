/* Send host. */

extern char far *ComPort;  /* Com port shared across routines */
extern char FullDuplex;  /* Full duplex shared across routines */
extern int far delay();
extern int far BlinkCaret();
extern int far TermChar(char);
extern long far UpperHost();
extern int far HostChoice();

/* Local call target for BCC. The object joiner resolves CharDelay in its own module. */
int far CharDelay() { }

/* Send host. Uses CharDelay and BlinkCaret. */
void far SendHost(long text)
{
    int value;  /* Result from CharDelay */
    char far *pos;  /* Result from UpperHost */
    long delayTime;  /* Delay time */

    value = CharDelay();
    pos = (char far *)UpperHost(text);
    while ((*(char far *)pos) != 0) {
        if (((*(char far *)pos) == 94 || (*(char far *)pos) == 96) && (*(char
            far *)(pos + 1)) == 64) {
            if ((((int (far *)())(*(long far *)(ComPort + 26)))(ComPort, 0))
                < 0) {
                break;
            }
            (*(int *)(char *)&pos) += 2;
        } else {
            if (HostChoice(pos, (char far *)&delayTime, value)) {
                pos = (*(char far * *)&delayTime);
            } else {
                if ((*(char far *)pos) != 127 && !FullDuplex) {
                    TermChar((*(char far *)pos));
                }
                if ((((int (far *)())(*(long far *)(ComPort + 26)))(ComPort,
                    (*(signed char far *)pos))) < 0) {
                    break;
                }
                delay(value);
                (*(int *)(char *)&pos)++;
            }
        }
    }
    BlinkCaret();
}
