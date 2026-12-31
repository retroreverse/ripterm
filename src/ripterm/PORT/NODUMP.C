/* Unsupported port dump request. */

extern char PortTxtPortDumpNotSupport[];  /* Display text for NoDump */

/* Dump no. */
int far NoDump(char far *port, long stream)
{
    ((int (far *)())stream)(PortTxtPortDumpNotSupport);
    return ((*(int far *)(port + 10)) = -24);
}
