/* Unlink port. */

extern char PortList[];
extern int far FreePort();

void far UnlinkPort(long port)
{
    char far *node;
    char far *prev;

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
