/* Transmit queue test. */

/* Determine the transmit empty. Called by HangUp. */
int far TxEmpty(char far *port)
{
    int temp;
    long offset;  /* Displacement */

    temp = (*(int far *)(port + 10));
    offset = ((long (far *)())(*(long far *)(port + 62)))(port);
    if (offset < 0L) {
        if (offset == (-24L)) {
            (*(int far *)(port + 10)) = temp;
            return 1;
        }
        return (*(int *)(char *)&offset);
    }
    return (!offset);
}
