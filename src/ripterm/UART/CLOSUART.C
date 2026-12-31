/* Restore the hardware and unlink the port. */

extern int far UnlinkPort();
extern int far FreePort();

/* Local call target for BCC. The object joiner resolves RestoreUart in its own module. */
int far RestoreUart() { }

/* Restore the hardware and unlink the port. Uses RestoreUart and UnlinkPort. */
int far CloseUart(char far *port)
{
    long uart;  /* Passed to RestoreUart */
    int result;  /* Result from RestoreUart */

    if ((*(int far *)(port + 12)) == (-1)) {
        return -5;
    }
    uart = (*(long far *)port);
    result = RestoreUart(uart);
    FreePort((*(long far *)port));
    UnlinkPort(port);
    return result;
}
