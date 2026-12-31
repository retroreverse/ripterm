/* Stop input. */

extern int far PortIn();
extern int far PortOut();

/* Stop input. Calls PortIn and PortOut. */
int far StopInput(char far *port, int value)
{
    int status;  /* Result from PortIn */
    char far *uart;  /* Serial controller state */

    uart = (*(char far * far *)port);
    if (value) {
        (*(int far *)(uart + 24)) = 1;
        if (!(*(int far *)(uart + 20))) {
            return ((*(int far *)(port + 10)) = -1);
        }
        status = PortIn((*(int far *)(uart + 10)) + 4);
        status &= ~(*(int far *)(uart + 20));
    } else {
        (*(int far *)(uart + 24)) = 0;
        status = PortIn((*(int far *)(uart + 10)) + 4);
        status |= (*(int far *)(uart + 20));
    }
    PortOut((*(int far *)(uart + 10)) + 4, status);
    return 0;
}
