/* Index try left. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxHasLeft();
extern int far IxMoveLeft();
extern int far IxTakeLeft();
extern long far CacheRead();
extern int far CacheWrite();

/* Handle try left in the index tree. Uses IxHasLeft and CacheWrite. */
int far IxTryLeft(char far *index, long page, char far *key, int slot, long
    size, int offset)
{
    int result;  /* Result from IxHasLeft */
    long offset2;  /* Result from CacheRead */
    long offset3;  /* Passed to CacheRead */

    offset3 = (*(long far *)((*(char far * far *)(index + 4)) + 32));
    if ((result = IxHasLeft(size, offset)) == (-1)) {
        return -1;
    }
    if (!result) {
        return 1;
    }
    if (!(offset2 = CacheRead(offset3, (*(long far *)(key + 4))))) {
        IxError = 6;
        IxErrorSite = 29;
        return -1;
    }
    result = IxMoveLeft(index, page, key, slot, offset2);
    if ((result == 4 || result == 5) && (IxTakeLeft(index, size, offset)) ==
        (-1)) {
        result = -1;
    }
    if ((CacheWrite(offset3, offset2, 0)) == (-1) && result != (-1)) {
        IxError = 8;
        IxErrorSite = 29;
        result = -1;
    }
    return result;
}
