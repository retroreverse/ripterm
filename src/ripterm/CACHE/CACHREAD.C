/* Cache read. */

extern char CacheList[];  /* Cache list shared across routines */
extern char CacheFiles[];  /* Cache files shared across routines */
extern int CacheError;  /* Cache error shared across routines */
extern long far CacheFind();
extern long far CacheVictim();
extern int far CacheTouch();
extern int far ReadPage();
extern int far ChainFind();

/* Read cache. Uses ChainFind and CacheTouch. */
long far CacheRead(char far *cache, long page)
{
    int value;  /* Passed to ReadPage */
    char far *pagePtr;  /* Result from CacheFind */
    long offset;  /* Passed to CacheFind */

    if (!(ChainFind(CacheFiles, cache))) {
        CacheError = 8;
        return 0L;
    }
    offset = (*(long far *)(cache + 6));
    value = (*(int far *)(cache + 4));
    if (!(ChainFind(CacheList, (*(long far *)(cache + 6))))) {
        CacheError = 1;
        return 0L;
    }
    CacheError = 0;
    if (!(pagePtr = (char far *)CacheFind(offset, value, page))) {
        if ((pagePtr = (char far *)CacheVictim(offset))) {
            if ((ReadPage(value, page, (*(int far *)(cache + 10)), (*(long
                far *)(pagePtr + 20)))) != 1) {
                CacheError = 4;
                return 0L;
            }
            (*(int far *)(pagePtr + 10)) = value;
            (*(long far *)(pagePtr + 12)) = page;
            (*(int far *)(pagePtr + 16)) = (*(int far *)(cache + 10));
            (*(int far *)(pagePtr + 18)) = 0;
        } else {
            CacheError = 3;
            return 0L;
        }
    }
    (*(int far *)(pagePtr + 8))++;
    CacheTouch(offset, pagePtr);
    return (*(long far *)(pagePtr + 20));
}
