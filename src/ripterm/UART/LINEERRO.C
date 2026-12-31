/* Accumulate UART line errors until cleared. */

extern int far PortIn();

int far LineErrors(char far *port)
{
    char far *uart;
    int status;

    uart = (*(char far * far *)port);
    status = PortIn((*(int far *)(uart + 10)) + 5);
    (*(int far *)(uart + 18)) |= status;
    return (*(int far *)(uart + 18)) & 30;
}
