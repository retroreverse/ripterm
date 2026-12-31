/* Wait for an empty transmitter holding register. */

extern int far PortIn();

int far WaitTx(char far *port)
{
    int status;
    char far *uart;

    uart = (*(char far * far *)port);
    do {
        status = PortIn((*(int far *)(uart + 10)) + 5);
        (*(int far *)(uart + 18)) |= status;
    } while (!(status & 32));
    return 0;
}
