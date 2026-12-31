/* Close port. */

extern int far UnlinkPort();

/* Close port. Calls UnlinkPort. */
int far ClosePort(long port)
{
    UnlinkPort(port);
    return 0;
}
