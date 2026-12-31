/* Index try right. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxHasRight();
extern int far IxMoveRight();
extern int far IxTakeRight();
extern long far CacheRead();
extern int far CacheWrite();

/* Handle try right in the index tree. Uses IxHasRight and CacheWrite. */
int far IxTryRight(char far *index, long page, char far *key, int slot, long
    size, int offset)
{
    int result;  /* Result from IxHasRight */
    long offset2;  /* Result from CacheRead */
    long offset3;  /* Passed to CacheRead */

    offset3 = (*(long far *)((*(char far * far *)(index + 4)) + 32));
    if ((result = IxHasRight(index, size, offset)) == (-1)) {
        return -1;
    }
    if (!result) {
        return 1;
    }
    if (!(offset2 = CacheRead(offset3, (*(long far *)(key + 8))))) {
        IxError = 6;
        IxErrorSite = 28;
        return -1;
    }
    result = IxMoveRight(index, page, key, slot, offset2);
    if ((result == 4 || result == 5) && (IxTakeRight(index, size, offset)) ==
        (-1)) {
        result = -1;
    }
    if ((CacheWrite(offset3, offset2, 0)) == (-1) && result != (-1)) {
        IxError = 8;
        IxErrorSite = 28;
        result = -1;
    }
    return result;
}
