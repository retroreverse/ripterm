/* Index move links. */

extern int far memmove();
extern int far IxCopyParent();

/* Move index links. Calls IxCopyParent. */
int far IxMoveLinks(long index, long page, char far *key, int slot)
{
    int value;
    char far *pagePtr;  /* Address of the index page */
    long offset;  /* Passed to memmove */

    if ((*(int far *)(key + 12)) > 0) {
        pagePtr = key + 16;
        if ((*(long far *)key) == (-1L)) {
            offset = (long)(pagePtr + (slot << 3));
            value = (*(int far *)(key + 12));
            value <<= 3;
        } else {
            offset = (long)(pagePtr + (slot * 12));
            value = (*(int far *)(key + 12)) * 12;
        }
        memmove(offset, pagePtr, value);
    }
    if ((*(long far *)key) != (-1L) && (IxCopyParent(index, page, key, slot))
        == (-1)) {
        return -1;
    }
    return 1;
}
