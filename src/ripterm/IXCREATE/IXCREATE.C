/* Index file creation. */

extern long IxCache;
extern int IxError;
extern int IxOperation;
extern int IxErrorSite;
extern int far close();
extern int far creat();
extern int far write();
extern long far IxNewFile();
extern long far IxFindFile();
extern int far IxFreeFile();
extern int far IxInitHeader();
extern int far IxPageSize();
extern long far IxNewHandle();
extern int far IxFreeHandle();
extern int far IxCompare();
extern long far CacheOpen();
extern int far CacheClose();

long far IxCreate(long index, long page, int key)
{
    int value;
    long result;
    char far *pagePtr;

    IxOperation = 4;
    IxErrorSite = 0;
    IxError = 0;
    if (!page) {
        page = IxCompare;
    }
    if (!key) {
        key = 512;
    }
    if (key < 37) {
        key = 37;
    }
    if ((IxPageSize()) < key) {
        IxError = 13;
        IxOperation = 4;
        IxErrorSite = 9;
        return 0L;
    }
    IxOperation = 4;
    if (!IxCache) {
        IxError = 3;
        IxErrorSite = 1;
        return 0L;
    }
    if (!(pagePtr = (char far *)IxFindFile(index)) && !(pagePtr = (char far
        *)IxNewFile(index))) {
        return 0L;
    }
    if ((result = IxNewHandle(page, pagePtr))) {
        if ((value = creat(pagePtr + 36, 438)) == (-1)) {
            IxFreeHandle(result);
            IxFreeFile(pagePtr);
            IxErrorSite = 1;
            IxError = 1;
            return 0L;
        }
        if ((write(value, (char far *)&key, 2)) != 2) {
            IxFreeHandle(result);
            IxFreeFile(pagePtr);
            close(value);
            IxErrorSite = 1;
            IxError = 8;
            return 0L;
        }
        close(value);
        if (!((*(long far *)(pagePtr + 32)) = CacheOpen(pagePtr + 36,
            IxCache))) {
            IxFreeHandle(result);
            IxFreeFile(pagePtr);
            IxErrorSite = 2;
            IxError = 2;
            return 0L;
        }
        if ((IxInitHeader(pagePtr, key)) != (-1)) {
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
