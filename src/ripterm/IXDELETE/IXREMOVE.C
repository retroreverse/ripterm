/* Index remove. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxPrune();
extern int far IxShrinkRoot();
extern int far IxDeletePage();
extern int far IxChild();

/* Remove index. Uses IxChild and IxShrinkRoot. */
int far IxRemove(char far *index, long page)
{
    int result;  /* Result from IxDeletePage */
    char far *pagePtr;  /* Address of the index page */
    long offset;  /* Displacement */

    pagePtr = (*(char far * far *)(index + 4));
    if ((IxChild(index, (*(long far *)(pagePtr + 2)), (char far *)&offset))
        == (-1)) {
        return -1;
    }
    if (offset == (-1L)) {
        if ((result = IxDeletePage(index, page, (*(long far *)(pagePtr + 2)),
            0L, 0)) != (-1)) {
            goto check;
        }
        return -1;
    }
    if (!offset) {
        IxError = 20;
        IxErrorSite = 26;
        return -1;
    }
    if ((result = IxPrune(index, page, (*(long far *)(pagePtr + 2)), 0L, 0))
        == (-1)) {
        return -1;
    }
check:;
    if (result == 3 && (result = IxShrinkRoot(index)) == (-1)) {
        return -1;
    }
    return result;
}
