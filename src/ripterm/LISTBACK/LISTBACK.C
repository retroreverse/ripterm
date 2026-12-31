/* Backward list offset. */

long far ListBack(char far *node, long count)
{
    long offset;

    if (!node) {
        return 0L;
    }
    offset = 0L;
    while (offset < count && node) {
        node = (*(char far * far *)(node + 4));
        offset += 1L;
    }
    return node;
}
