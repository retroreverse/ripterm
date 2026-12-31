/* RTS CTS. */

extern int far PortIn();
extern int far PortOut();

int far RtsCts(char far *port, int value)
{
    int status;
    char far *uart;

    uart = (*(char far * far *)port);
    if (value) {
        (*(int far *)(uart + 20)) = 2;
        (*(int far *)(uart + 22)) = 16;
    } else {
        (*(int far *)(uart + 20)) = 0;
        (*(int far *)(uart + 22)) = 0;
    }
    status = PortIn((*(int far *)(uart + 10)) + 4);
    status |= 2;
    PortOut((*(int far *)(uart + 10)) + 4, status);
    return 0;
}
