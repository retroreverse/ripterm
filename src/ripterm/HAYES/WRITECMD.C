/* Write command. */

extern int far PortString();

/* Write command. Calls PortString. */
int far WriteCommand(char far *port, long text, int terminator)
{
    int result;  /* Result from PortString */
    int temp;

    result = PortString(port, text, terminator);
    if ((*(int far *)(port + 10)) < 0) {
        return (*(int far *)(port + 10));
    }
    temp = (*(int far *)(port + 10));
    do {
    } while ((((long (far *)())(*(long far *)(port + 62)))(port)) > 0L);
    if ((*(int far *)(port + 10)) == (-24)) {
        (*(int far *)(port + 10)) = temp;
    }
    return result;
}
