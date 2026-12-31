/* Cache grow. */

extern char CacheList[];  /* Cache list shared across routines */
extern int CacheError;  /* Cache error shared across routines */
extern long far malloc();
extern int far memset();
extern int far CacheAppend();
extern int far ChainFind();

/* Increase the space available for cached pages. */
int far CacheGrow(char far *cache, int page)
{
    int i;
    char far *pagePtr;  /* Result from malloc */

    if (!(ChainFind(CacheList, cache))) {
        CacheError = 1;
        return 0;
    }
    CacheError = 0;
    i = 0;
    while (i < page) {
        pagePtr = (char far *)malloc((*(int far *)(cache + 12)) + 24);
        if (!pagePtr) {
            CacheError = 2;
            break;
        }
        CacheAppend(cache, pagePtr);
        (*(int far *)(pagePtr + 8)) = 0;
        (*(int far *)(pagePtr + 10)) = -1;
        (*(long far *)(pagePtr + 12)) = -1L;
        (*(int far *)(pagePtr + 18)) = 0;
        (*(long far *)(pagePtr + 20)) = (long)(pagePtr + 24);
        memset((*(long far *)(pagePtr + 20)), 0, (*(int far *)(cache + 12)));
        i++;
    }
    return i;
}
