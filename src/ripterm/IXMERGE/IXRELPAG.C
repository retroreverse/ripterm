/* Index release page. */

extern int far IxUnlink();
extern int far IxFreePage();

/* Release index page. Calls IxUnlink and IxFreePage. */
int far IxReleasePage(char far *index, long page, char far *key)
{
    char far *pagePtr;  /* Address of the index page */

    pagePtr = (*(char far * far *)(index + 4));
    if ((*(long far *)key) == (-1L)) {
        if (!(*(long far *)(key + 4))) {
            (*(long far *)(pagePtr + 10)) = (*(long far *)(key + 8));
        }
        if (!(*(long far *)(key + 8))) {
            (*(long far *)(pagePtr + 14)) = (*(long far *)(key + 4));
        }
    }
    if ((*(long far *)(key + 4)) && (IxUnlink(index, (*(long far *)(key + 4)),
        (*(long far *)(key + 8)))) == (-1)) {
        return -1;
    }
    if ((*(long far *)(key + 8)) && (IxFreePage(index, (*(long far *)(key +
        8)), (*(long far *)(key + 4)))) == (-1)) {
        return -1;
    }
    (*(long far *)(key + 4)) = (*(long far *)(pagePtr + 18));
    (*(long far *)key) = 0L;
    (*(long far *)(pagePtr + 18)) = page;
    return 1;
}
