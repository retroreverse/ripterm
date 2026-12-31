/* Open an index. */

extern long IxCache;  /* Index cache shared across routines */
extern int IxError;  /* Index error shared across routines */
extern int IxOperation;  /* Index operation shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int CacheError;  /* Cache error shared across routines */
extern long far IxNewFile();
extern long far IxFindFile();
extern int far IxFreeFile();
extern int far IxReadHeader();
extern long far IxNewHandle();
extern int far IxFreeHandle();
extern int far IxCompare();
extern long far CacheOpen();
extern int far CacheClose();

/* Open index. Uses IxFindFile and CacheClose. */
long far IxOpen(long index, long page)
{
    long result;  /* Result from IxNewHandle */
    char far *pagePtr;  /* Result from IxFindFile */

    IxOperation = 6;
    IxErrorSite = 0;
    IxError = 0;
    if (!page) {
        page = IxCompare;
    }
    if (!IxCache) {
        IxError = 3;
        IxErrorSite = 2;
        return 0L;
    }
    if (!(pagePtr = (char far *)IxFindFile(index)) && !(pagePtr = (char far
        *)IxNewFile(index))) {
        return 0L;
    }
    if ((result = IxNewHandle(page, pagePtr))) {
        if ((*(int far *)(pagePtr + 30))) {
            goto resume;
        }
        if (!((*(long far *)(pagePtr + 32)) = CacheOpen(pagePtr + 36,
            IxCache))) {
            IxFreeHandle(result);
            IxFreeFile(pagePtr);
            IxErrorSite = 2;
            if (CacheError == 7) {
                IxError = 13;
                return 0L;
            }
            IxError = 2;
            return 0L;
        }
        if ((IxReadHeader(pagePtr)) != (-1)) {
            goto resume;
        }
        CacheClose((*(long far *)(pagePtr + 32)));
        IxFreeHandle(result);
    }
    IxFreeFile(pagePtr);
    return 0L;
resume:;
    (*(int far *)(pagePtr + 30))++;
    return result;
}
