/* Serial string output. */

extern unsigned far strlen();

/* Determine the port string. Calls strlen. */
int far PortString(char far *port, long text, int endChar)
{
    (*(int far *)(port + 16)) = 0;
    if (endChar < (-2) || endChar > 255) {
        return ((*(int far *)(port + 10)) = -7);
    }
    ((int (far *)())(*(long far *)(port + 78)))(port, text, strlen(text));
    if ((*(int far *)(port + 10)) >= 0) {
        if (endChar >= 0) {
            ((int (far *)())(*(long far *)(port + 26)))(port, endChar);
        } else {
            if (endChar == (-2)) {
                ((int (far *)())(*(long far *)(port + 26)))(port, 13);
                ((int (far *)())(*(long far *)(port + 26)))(port, 10);
            }
        }
    }
    return (*(int far *)(port + 10));
}
