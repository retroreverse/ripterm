/* Echo locally in half duplex, then send to the port. */

extern char far *ComPort;  /* Com port shared across routines */
extern char FullDuplex;  /* Full duplex shared across routines */
extern int far BlinkCaret();

/* Local call target for BCC. The object joiner resolves TermChar in its own module. */
int far TermChar(char ch) { }

/* Feed the next character to the UART transmitter. */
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
