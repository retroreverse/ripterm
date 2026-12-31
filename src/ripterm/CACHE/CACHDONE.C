/* Cache done. */

extern char CacheList[];
extern int CacheError;
extern int far farfree();
extern int far WritePage();
extern int far ChainFind();
extern int far ChainRemove();

int far CacheDone(char far *cache)
{
    char far *pagePtr;
    long offset;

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
