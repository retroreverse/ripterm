/* Index split page. */

extern long far IxAllocPage();
extern int far IxFreePage();
extern int far IxInitBranch();
extern int far IxInitLeaf();
extern int far CacheWrite();

/* Split index page. Uses IxAllocPage and IxFreePage. */
int far IxSplitPage(char far *index, long page, char far *key)
{
    long offset;  /* Result from IxAllocPage */
    long offset2;  /* Offset 2 */
    char far *pagePtr;  /* Address of the index page */

    pagePtr = (*(char far * far *)(index + 4));
    if (!(offset = IxAllocPage(index, (char far *)&offset2))) {
        return -1;
    }
    if ((*(long far *)key) == (-1L)) {
        IxInitLeaf(offset, page, (*(long far *)(key + 8)), (*(int far
            *)pagePtr));
    } else {
        IxInitBranch(offset, (*(long far *)key), page, (*(long far *)(key +
            8)), (*(int far *)pagePtr));
    }
    if ((CacheWrite((*(long far *)(pagePtr + 32)), offset, 0)) != 1) {
        return -1;
    }
    if (!(*(long far *)(key + 8))) {
        if ((*(long far *)key) == (-1L)) {
            (*(long far *)(pagePtr + 14)) = offset2;
        }
    } else {
        if ((IxFreePage(index, (*(long far *)(key + 8)), offset2)) == (-1)) {
            return -1;
        }
    }
    (*(long far *)(key + 8)) = offset2;
    return 1;
}
