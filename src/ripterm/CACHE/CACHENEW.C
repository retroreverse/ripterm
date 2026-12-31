/* Cache new. */

extern char CacheList[];
extern char CacheFiles[];
extern int CacheError;
extern int far memset();
extern long far CacheVictim();
extern int far CacheTouch();
extern int far ChainFind();

long far CacheNew(char far *cache, long page)
{
    char far *pagePtr;
    char far *pagePtr2;

    if (!(ChainFind(CacheFiles, cache))) {
        CacheError = 8;
    } else {
        if (!(ChainFind(CacheList, (pagePtr2 = (*(char far * far *)(cache +
            6)))))) {
            CacheError = 1;
        } else {
            CacheError = 0;
            if ((pagePtr = (char far *)CacheVictim(pagePtr2))) {
                (*(int far *)(pagePtr + 8))++;
                (*(int far *)(pagePtr + 10)) = (*(int far *)(cache + 4));
                (*(long far *)(pagePtr + 12)) = page;
                (*(int far *)(pagePtr + 16)) = (*(int far *)(cache + 10));
                (*(int far *)(pagePtr + 18)) = 0;
                memset((*(long far *)(pagePtr + 20)), 0, (*(int far
                    *)(pagePtr2 + 12)));
                CacheTouch(pagePtr2, pagePtr);
                return (*(long far *)(pagePtr + 20));
            }
            CacheError = 3;
        }
    }
    return 0L;
}
