/* Append a list node. */

extern long AllocHook;  /* Allocate hook shared across routines */
extern int far setmem(char far *, int, char);

/* List append. Calls setmem. */
long far ListAppend(char far *list, long item, long target)
{
    char far *node;  /* Passed to setmem */
    char far *tail;  /* Queue tail */

    if (!(node = (char far *)((long (far *)())AllocHook)(12))) {
        return 0L;
    }
    setmem(node, 12, (char)0);
    (*(long far *)(node + 8)) = item;
    if (!(*(long far *)(list + 8))) {
        (*(long far *)(list + 8)) = ((*(long far *)(list + 12)) = (*(long
            *)&node));
        (*(long far *)list) = 1L;
    } else {
        tail = (*(char far * far *)(list + 8));
        (*(long far *)list) += 1L;
        while (tail) {
            if ((((int (far *)())target)((*(long far *)(tail + 8)), item)) >=
                0) {
                if (!(*(long far *)(tail + 4))) {
                    (*(long far *)(tail + 4)) = (*(long *)&node);
                    (*(long far *)node) = (*(long *)&tail);
                    (*(long far *)(list + 8)) = (*(long *)&node);
                } else {
                    (*(long far *)node) = (*(long *)&tail);
                    (*(long far *)(node + 4)) = (*(long far *)(tail + 4));
                    (*(long far *)((*(char far * far *)node) + 4)) = (*(long
                        *)&node);
                    (*(long far *)(*(char far * far *)(node + 4))) = (*(long
                        *)&node);
                }
                return node;
            }
            tail = (*(char far * far *)tail);
        }
        (*(long far *)(*(char far * far *)(list + 12))) = (*(long *)&node);
        (*(long far *)(node + 4)) = (*(long far *)(list + 12));
        (*(long far *)(list + 12)) = (*(long *)&node);
    }
    return node;
}
