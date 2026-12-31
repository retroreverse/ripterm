/* Tx count. */

extern int far PortIn();

long far TxCount(char far *port)
{
    int status;
    char far *uart;

    uart = (*(char far * far *)port);
    status = PortIn((*(int far *)(uart + 10)) + 5);
    (*(int far *)(uart + 18)) |= status;
    if (status & 32) {
        return 0L;
    }
    return 1L;
}
