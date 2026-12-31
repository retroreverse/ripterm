/* Tx space. */

extern int far PortIn();

/* Determine the transmit space. Calls PortIn. */
long far TxSpace(char far *port)
{
    int status;  /* Result from PortIn */
    char far *uart;  /* Serial controller state */

    uart = (*(char far * far *)port);
    status = PortIn((*(int far *)(uart + 10)) + 5);
    (*(int far *)(uart + 18)) |= status;
    if (status & 32) {
        return 1L;
    }
    return 0L;
}
