/* Cache flush. */

extern char CacheList[];  /* Cache list shared across routines */
extern char CacheFiles[];  /* Cache files shared across routines */
extern int CacheError;  /* Cache error shared across routines */
extern int far WritePage();
extern int far ChainFind();

/* Flush cache. Calls ChainFind and WritePage. */
int far CacheFlush(char far *cache)
{
    int result;  /* Value returned to the caller */
    char far *pagePtr;  /* Address of the index page */
    char far *pagePtr2;  /* Page pointer 2 */

    CacheError = 0;
    result = 1;
    pagePtr2 = (*(char far * far *)(cache + 6));
    if (!(ChainFind(CacheFiles, cache))) {
        CacheError = 8;
        return -1;
    }
    if (!(ChainFind(CacheList, pagePtr2))) {
        CacheError = 1;
        return -1;
    }
    pagePtr = (*(char far * far *)(pagePtr2 + 4));
    for (; pagePtr; pagePtr = (*(char far * far *)pagePtr)) {
        if ((*(int far *)(pagePtr + 10)) == (*(int far *)(cache + 4)) &&
            (*(int far *)(pagePtr + 18))) {
            if ((WritePage((*(int far *)(cache + 4)), (*(long far *)(pagePtr
                + 12)), (*(int far *)(cache + 10)), (*(long far *)(pagePtr +
                20)))) != 1) {
                CacheError = 4;
                result = -1;
            } else {
                (*(int far *)(pagePtr + 18)) = 0;
            }
        }
    }
    return result;
}
