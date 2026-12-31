/* Tx count. */

extern int far PortIn();

/* Count transmit. Calls PortIn. */
long far TxCount(char far *port)
{
    int status;  /* Result from PortIn */
    char far *uart;  /* Serial controller state */

    uart = (*(char far * far *)port);
    status = PortIn((*(int far *)(uart + 10)) + 5);
    (*(int far *)(uart + 18)) |= status;
    if (status & 32) {
        return 0L;
    }
    return 1L;
}
