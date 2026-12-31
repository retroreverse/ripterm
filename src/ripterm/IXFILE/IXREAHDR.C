/* Index read header. */

extern int IxError;
extern int IxErrorSite;
extern int far IxValidFile();
extern int far IxHeaderSum();
extern long far CacheRead();
extern int far CacheRelease();

int far IxReadHeader(char far *index)
{
    char far *pagePtr;

    if (!(IxValidFile(index))) {
    resume:;
        IxErrorSite = 7;
        return -1;
    }
    if (!(pagePtr = (char far *)CacheRead((*(long far *)(index + 32)), 0L))) {
        IxError = 6;
        goto resume;
    }
    if ((IxHeaderSum(pagePtr, 12)) != (*(int far *)(pagePtr + 24))) {
        CacheRelease((*(long far *)(index + 32)), pagePtr);
        IxError = 12;
        goto resume;
    }
    (*(int far *)index) = (*(int far *)pagePtr);
    (*(long far *)(index + 2)) = (*(long far *)(pagePtr + 2));
    (*(long far *)(index + 6)) = (*(long far *)(pagePtr + 6));
    (*(long far *)(index + 10)) = (*(long far *)(pagePtr + 10));
    (*(long far *)(index + 14)) = (*(long far *)(pagePtr + 14));
    (*(long far *)(index + 18)) = (*(long far *)(pagePtr + 18));
    (*(int far *)(index + 22)) = (*(int far *)(pagePtr + 22));
    if ((CacheRelease((*(long far *)(index + 32)), pagePtr)) == (-1)) {
        IxError = 9;
        goto resume;
    }
    return 1;
}
