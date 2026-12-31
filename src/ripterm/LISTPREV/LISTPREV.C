/* Backward list traversal. */

/* List previous. Called by EarlierPage. */
int far ListPrev(char far *node, int count)
{
    int i;

    if (!node) {
        return 0;
    }
    i = 0;
    while (i < count && node) {
        node = (*(char far * far *)(node + 4));
        i++;
    }
    if (i < count) return 0;
    else if (!node) return 0;
    else if (*(long far *)(node + 4)) return 1;
    else return 0;
}
