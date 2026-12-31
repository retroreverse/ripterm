/* Index new root. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern long far IxAllocPage();
extern int far IxInitBranch();
extern int far CacheWrite();

/* Handle new root in the index tree. Uses IxAllocPage and CacheWrite. */
int far IxNewRoot(char far *index)
{
    char far *pagePtr;  /* Result from IxAllocPage */
    long offset;  /* Displacement */
    char far *pagePtr2;  /* Page pointer 2 */

    pagePtr2 = (*(char far * far *)(index + 4));
    if (!(pagePtr = (char far *)IxAllocPage(index, (char far *)&offset))) {
    resume:;
        IxErrorSite = 38;
        return -1;
    }
    IxInitBranch(pagePtr, (*(long far *)(pagePtr2 + 2)), 0L, 0L, (*(int far
        *)pagePtr2));
    (*(int far *)(pagePtr + 12)) = 0;
    if ((CacheWrite((*(long far *)(pagePtr2 + 32)), pagePtr, 0)) == (-1)) {
        IxError = 8;
        goto resume;
    }
    (*(long far *)(pagePtr2 + 2)) = offset;
    (*(int far *)(pagePtr2 + 22))++;
    return 1;
}
