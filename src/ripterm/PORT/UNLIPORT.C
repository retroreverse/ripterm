/* Unlink port. */

extern char PortList[];  /* Port list shared across routines */
extern int far FreePort();

/* Handle unlink port. Calls FreePort. */
void far UnlinkPort(long port)
{
    char far *node;  /* Local copy of PortList */
    char far *prev;  /* Link to the preceding entry */

    node = PortList;
    prev = (*(char far * *)PortList);
    while (prev && (*(long *)&prev) != port) {
        node = prev + 4;
        prev = (*(char far * far *)(prev + 4));
    }
    if (prev) {
        (*(long far *)node) = (*(long far *)(prev + 4));
    }
    FreePort(port);
}
