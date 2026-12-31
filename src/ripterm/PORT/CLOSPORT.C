/* Close port. */

extern int far UnlinkPort();

int far ClosePort(long port)
{
    UnlinkPort(port);
    return 0;
}
