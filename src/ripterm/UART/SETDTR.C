/* Change DTR without disturbing RTS. */

extern int far PortIn();
extern int far PortOut();

int far SetDtr(char far *port, int value)
{
    int status;
    char far *uart;

    uart = (*(char far * far *)port);
    status = PortIn((*(int far *)(uart + 10)) + 4);
    if (value) {
        status |= 1;
    } else {
        status &= -2;
    }
    PortOut((*(int far *)(uart + 10)) + 4, status);
    return 0;
}
