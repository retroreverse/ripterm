/* Send host. */

extern char far *ComPort;
extern char FullDuplex;
extern int far delay();
extern int far BlinkCaret();
extern int far TermChar(char);
extern long far UpperHost();
extern int far HostChoice();

int far CharDelay() { }

void far SendHost(long text)
{
    int value;
    char far *pos;
    long delayTime;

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
