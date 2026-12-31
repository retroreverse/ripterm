/* Change RTS without disturbing DTR. */

extern int far PortIn();
extern int far PortOut();

/* Change RTS without disturbing DTR. Calls PortIn and PortOut. */
int far SetRts(char far *port, int value)
{
    int status;  /* Result from PortIn */
    char far *uart;  /* Serial controller state */

    uart = (*(char far * far *)port);
    status = PortIn((*(int far *)(uart + 10)) + 4);
    if (value) {
        status |= 2;
    } else {
        status &= -3;
    }
    PortOut((*(int far *)(uart + 10)) + 4, status);
    return 0;
}
