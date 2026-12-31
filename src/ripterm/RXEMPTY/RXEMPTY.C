/* Receive queue test. */

/* Receive empty. */
int far RxEmpty(char far *port)
{
    long offset;  /* Displacement */

    offset = ((long (far *)())(*(long far *)(port + 70)))(port);
    if (offset < 0L) {
        return (*(int *)(char *)&offset);
    }
    if (!offset) {
        return 1;
    }
    return 0;
}
