/* Remove a list node. */

extern int far farfree();

/* List delete. Calls farfree. */
int far ListDelete(char far *list, char far *node, int limit)
{
    if (!node || !list || !(*(long far *)(list + 8))) {
        return 0;
    }
    if (!(*(long far *)(node + 4))) {
        (*(long far *)(list + 8)) = (*(long far *)node);
        if (*(long far *)node) {
            (*(long far *)((*(char far * far *)node) + 4)) = 0L;
        } else {
            (*(long far *)(list + 12)) = 0L;
        }
    } else {
        if (!(*(long far *)node)) {
            (*(long far *)(list + 12)) = (*(long far *)(node + 4));
            if (*(long far *)(node + 4)) {
                (*(long far *)(*(char far * far *)(node + 4))) = 0L;
            } else {
                (*(long far *)(list + 8)) = 0L;
            }
        } else {
            (*(long far *)(*(char far * far *)(node + 4))) = (*(long far
                *)node);
            (*(long far *)((*(char far * far *)node) + 4)) = (*(long far
                *)(node + 4));
        }
    }
    (*(long far *)list) -= 1L;
    if (limit && (*(long far *)(node + 8))) {
        farfree((*(long far *)(node + 8)));
    }
    farfree(node);
    return 1;
}
