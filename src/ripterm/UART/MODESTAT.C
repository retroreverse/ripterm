/* Return the modem status register. */

extern int far PortIn();

/* Return the modem status register. Calls PortIn. */
int far ModemStatus(char far *port)
{
    char far *uart;  /* Serial controller state */
    int status;  /* Result from PortIn */

    uart = (*(char far * far *)port);
    status = PortIn((*(int far *)(uart + 10)) + 6);
    return status;
}
