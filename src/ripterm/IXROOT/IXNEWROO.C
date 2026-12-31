/* Index new root. */

extern int IxError;
extern int IxErrorSite;
extern long far IxAllocPage();
extern int far IxInitBranch();
extern int far CacheWrite();

int far IxNewRoot(char far *index)
{
    char far *pagePtr;
    long offset;
    char far *pagePtr2;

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
