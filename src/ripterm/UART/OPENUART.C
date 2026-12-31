/* Set up the port descriptor and its receive queue. */

extern int far ModemStatus();
extern int far LineErrors();
extern int far ClearErrors();
extern int far SetLine();
extern int far InitUart();
extern int far SetDtr();
extern int far SetRts();
extern int far CloseUart();
extern int far WriteChar();
extern int far WriteBuffer();
extern int far WaitTx();
extern int far TxSpace();
extern int far TxCount();
extern int far RxSpace();
extern int far RxCount();
extern int far RtsCts();
extern int far DtrDsr();
extern int far ReadBuffer();
extern int far PeekChar();
extern int far StopInput();
extern int far CopyRing();
extern int far PortCheck();
extern int far LinkPort();
extern int far UnlinkPort();
extern int far ErrorPort();
extern long far AllocPort();

/* Local call target for BCC. The object joiner resolves BindUart in its own module. */
int far BindUart(char far * port, char far * speed, char mode, char far *
    settings) { }

/* Set up the port descriptor and its receive queue. Uses AllocPort and BindUart. */
long far OpenUart(int number, long speed, char bits, long parity)
{
    char far *uart;  /* Result from AllocPort */

    uart = (char far *)AllocPort(122);
    if (!uart) {
    doErrorPort:;
        ErrorPort();
    } else {
        (*(int far *)(uart + 8)) = number;
        (*(int far *)(uart + 12)) = 7;
        LinkPort(uart);
        (*(long far *)uart) = AllocPort(4128);
        if (!(*(long far *)uart)) {
            UnlinkPort(uart);
            goto doErrorPort;
        }
        (*(long far *)(uart + 34)) = CopyRing;
        (*(long far *)(uart + 18)) = ReadBuffer;
        (*(long far *)(uart + 22)) = PeekChar;
        (*(long far *)(uart + 26)) = WriteChar;
        (*(long far *)(uart + 66)) = RxSpace;
        (*(long far *)(uart + 70)) = RxCount;
        (*(long far *)(uart + 58)) = TxSpace;
        (*(long far *)(uart + 62)) = TxCount;
        (*(long far *)(uart + 74)) = WaitTx;
        (*(long far *)(uart + 78)) = WriteBuffer;
        (*(long far *)(uart + 30)) = CloseUart;
        (*(long far *)(uart + 42)) = RtsCts;
        (*(long far *)(uart + 46)) = DtrDsr;
        (*(long far *)(uart + 50)) = SetDtr;
        (*(long far *)(uart + 54)) = SetRts;
        (*(long far *)(uart + 82)) = InitUart;
        (*(long far *)(uart + 90)) = SetLine;
        (*(long far *)(uart + 98)) = LineErrors;
        (*(long far *)(uart + 102)) = ClearErrors;
        (*(long far *)(uart + 106)) = StopInput;
        (*(long far *)(uart + 94)) = ModemStatus;
        (*(long far *)(uart + 86)) = PortCheck;
        (*(int far *)(uart + 10)) = BindUart(uart, (*(char far * *)&speed),
            bits, (*(char far * *)&parity));
        return uart;
    }
}
