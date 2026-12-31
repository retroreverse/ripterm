/* Release the nodes and optionally their contents. */

extern int far farfree();

/* Release the nodes and optionally their contents. Calls farfree. */
int far ListFree(char far *list, int dispose)
{
    int i;
    char far *node;  /* Node */
    long next;  /* Link to the next entry */

    i = 0;
    if (!list || !(*(long far *)(list + 8))) {
        return 0;
    }
    node = (*(char far * far *)(list + 8));
    while (node) {
        i++;
        if (dispose && (*(long far *)(node + 8))) {
            farfree((*(long far *)(node + 8)));
        }
        next = (*(long far *)node);
        farfree(node);
        node = (*(char far * *)&next);
    }
    (*(long far *)list) = 0L;
    (*(long far *)(list + 8)) = 0L;
    (*(long far *)(list + 12)) = 0L;
    return i;
}
