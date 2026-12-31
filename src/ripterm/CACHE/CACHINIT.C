/* Cache init. */

extern char CacheList[];  /* Cache list shared across routines */
extern int CacheError;  /* Cache error shared across routines */
extern int far farfree();
extern long far malloc();
extern int far CacheGrow();
extern int far CacheShrink();
extern int far ChainAdd();
extern int far ChainRemove();

/* Initialize cache. Uses ChainAdd and ChainRemove. */
long far CacheInit(int cache, int page)
{
    char far *pagePtr;  /* Result from malloc */
    int temp;

    CacheError = 0;
    pagePtr = (char far *)malloc(14);
    if (!pagePtr) {
    resume:;
        CacheError = 2;
        return 0L;
    }
    ChainAdd(CacheList, pagePtr);
    (*(long far *)(pagePtr + 4)) = 0L;
    (*(long far *)(pagePtr + 8)) = 0L;
    (*(int far *)(pagePtr + 12)) = cache;
    if ((temp = CacheGrow(pagePtr, page)) != page) {
        CacheShrink(pagePtr, temp);
        ChainRemove(CacheList, pagePtr);
        farfree(pagePtr);
        goto resume;
    }
    return pagePtr;
}
