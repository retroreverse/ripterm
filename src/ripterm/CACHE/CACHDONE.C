/* Cache done. */

extern char CacheList[];  /* Cache list shared across routines */
extern int CacheError;  /* Cache error shared across routines */
extern int far farfree();
extern int far WritePage();
extern int far ChainFind();
extern int far ChainRemove();

/* Determine the cache done. Uses ChainFind and ChainRemove. */
int far CacheDone(char far *cache)
{
    char far *pagePtr;  /* Address of the index page */
    long offset;  /* Displacement */

    if (!(ChainFind(CacheList, cache))) {
        CacheError = 1;
        return -1;
    }
    CacheError = 0;
    pagePtr = (*(char far * far *)(cache + 4));
    while (pagePtr) {
        if ((*(int far *)(pagePtr + 18)) && (WritePage((*(long far *)(pagePtr
            + 10)), (*(long far *)(pagePtr + 14)), (*(long far *)(pagePtr +
            20)))) != 1) {
            CacheError = 4;
        }
        offset = (*(long far *)pagePtr);
        farfree(pagePtr);
        pagePtr = (*(char far * *)&offset);
    }
    ChainRemove(CacheList, cache);
    farfree(cache);
    return (!CacheError ? 1 : -1);
}
