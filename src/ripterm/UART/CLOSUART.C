/* Restore the hardware and unlink the port. */

extern int far UnlinkPort();
extern int far FreePort();

int far RestoreUart() { }

int far CloseUart(char far *port)
{
    long uart;
    int result;

    if ((*(int far *)(port + 12)) == (-1)) {
        return -5;
    }
    uart = (*(long far *)port);
    result = RestoreUart(uart);
    FreePort((*(long far *)port));
    UnlinkPort(port);
    return result;
}
