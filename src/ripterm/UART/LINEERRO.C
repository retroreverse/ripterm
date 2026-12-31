/* Accumulate UART line errors until cleared. */

extern int far PortIn();

/* Accumulate UART line errors until cleared. Calls PortIn. */
int far LineErrors(char far *port)
{
    char far *uart;  /* Serial controller state */
    int status;  /* Result from PortIn */

    uart = (*(char far * far *)port);
    status = PortIn((*(int far *)(uart + 10)) + 5);
    (*(int far *)(uart + 18)) |= status;
    return (*(int far *)(uart + 18)) & 30;
}
