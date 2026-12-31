/* Wait for an empty transmitter holding register. */

extern int far PortIn();

/* Wait for an empty transmitter holding register. Calls PortIn. */
int far WaitTx(char far *port)
{
    int status;  /* Result from PortIn */
    char far *uart;  /* Serial controller state */

    uart = (*(char far * far *)port);
    do {
        status = PortIn((*(int far *)(uart + 10)) + 5);
        (*(int far *)(uart + 18)) |= status;
    } while (!(status & 32));
    return 0;
}
