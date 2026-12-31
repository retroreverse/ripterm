/* Clear errors. */

extern int far PortIn();

int far ClearErrors(char far *port)
{
    char far *uart;

    uart = (*(char far * far *)port);
    (*(int far *)(uart + 18)) = 0;
    PortIn((*(int far *)(uart + 10)) + 5);
    return 0;
}
