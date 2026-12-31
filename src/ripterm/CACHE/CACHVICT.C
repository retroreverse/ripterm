/* Cache victim. */

extern int CacheError;  /* Cache error shared across routines */
extern int far WritePage();

/* Select a cache page for replacement. */
long far CacheVictim(char far *cache)
{
    char far *pagePtr;  /* Value returned to the caller */

    CacheError = 0;
    pagePtr = (*(char far * far *)(cache + 4));
    for (; pagePtr; pagePtr = (*(char far * far *)pagePtr)) {
        if (!(*(int far *)(pagePtr + 8))) {
            if ((*(int far *)(pagePtr + 18)) == 1 && (WritePage((*(long far
                *)(pagePtr + 10)), (*(long far *)(pagePtr + 14)), (*(long far
                *)(pagePtr + 20)))) != 1) {
                CacheError = 4;
            } else {
                (*(int far *)(pagePtr + 18)) = 0;
                (*(int far *)(pagePtr + 10)) = -1;
                (*(long far *)(pagePtr + 12)) = -1L;
                return pagePtr;
            }
        }
    }
    CacheError = 3;
    return 0L;
}
