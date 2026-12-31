/* Forward list offset. */

/* List forward. */
long far ListForward(char far *node, long count)
{
    long offset;  /* Displacement */

    if (!node) {
        return 0L;
    }
    offset = 0L;
    while (offset < count && node) {
        node = (*(char far * far *)node);
        offset += 1L;
    }
    return node;
}
