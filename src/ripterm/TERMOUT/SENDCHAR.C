/* Echo locally in half duplex, then send to the port. */

extern char far *ComPort;
extern char FullDuplex;
extern int far BlinkCaret();

int far TermChar(char ch) { }

void far SendChar(unsigned char ch)
{
    if (ch != 127) {
        if (!FullDuplex) {  /* local echo */
            TermChar(ch);
        }
        BlinkCaret();
    }
    ((int (far *)())(*(long far *)(ComPort + 26)))(ComPort, ch);
}
