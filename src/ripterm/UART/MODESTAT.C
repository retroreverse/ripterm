/* Return the modem status register. */

extern int far PortIn();

int far ModemStatus(char far *port)
{
    char far *uart;
    int status;

    uart = (*(char far * far *)port);
    status = PortIn((*(int far *)(uart + 10)) + 6);
    return status;
}
