/* Index write header. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxValidFile();
extern int far IxHeaderSum();
extern long far CacheRead();
extern int far CacheWrite();

/* Write index header. Uses IxValidFile and CacheWrite. */
int far IxWriteHeader(char far *index)
{
    char far *pagePtr;  /* Result from CacheRead */

    if (!(IxValidFile(index))) {
    resume:;
        IxErrorSite = 8;
        return -1;
    }
    if (!(pagePtr = (char far *)CacheRead((*(long far *)(index + 32)), 0L))) {
        IxError = 6;
        goto resume;
    }
    (*(int far *)pagePtr) = (*(int far *)index);
    (*(long far *)(pagePtr + 2)) = (*(long far *)(index + 2));
    (*(long far *)(pagePtr + 6)) = (*(long far *)(index + 6));
    (*(long far *)(pagePtr + 10)) = (*(long far *)(index + 10));
    (*(long far *)(pagePtr + 14)) = (*(long far *)(index + 14));
    (*(long far *)(pagePtr + 18)) = (*(long far *)(index + 18));
    (*(int far *)(pagePtr + 22)) = (*(int far *)(index + 22));
    (*(int far *)(pagePtr + 24)) = IxHeaderSum(index, 12);
    if ((CacheWrite((*(long far *)(index + 32)), pagePtr, 1)) == (-1)) {
        IxError = 8;
        goto resume;
    }
    return 1;
}
