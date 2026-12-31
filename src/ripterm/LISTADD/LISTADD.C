/* Allocate a new node and attach the caller data. */

extern long AllocHook;  /* Allocate hook shared across routines */
extern int far setmem(char far *, int, char);

/* Allocate a new node and attach the caller data. Calls setmem. */
long far ListAdd(char far *list, long item)
{
    char far *node;  /* Passed to setmem */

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
        if (!(*(long far *)(*(char far * far *)(list + 8)))) {
            (*(long far *)(*(char far * far *)(list + 8))) = (*(long *)&node);
            (*(long far *)(node + 4)) = (*(long far *)(list + 8));
            (*(long far *)(list + 12)) = (*(long *)&node);
            (*(long far *)list) = 2L;
        } else {
            (*(long far *)(node + 4)) = (*(long far *)(list + 12));
            (*(long far *)(*(char far * far *)(list + 12))) = (*(long *)&node);
            (*(long far *)(list + 12)) = (*(long *)&node);
            (*(long far *)list) += 1L;
        }
    }
    return node;
}
