/* Unsupported port dump request. */

extern char PortTxtPortDumpNotSupport[];

int far NoDump(char far *port, long stream)
{
    ((int (far *)())stream)(PortTxtPortDumpNotSupport);
    return ((*(int far *)(port + 10)) = -24);
}
