/* Cache close. */

extern char CacheFiles[];  /* Cache files shared across routines */
extern int CacheError;  /* Cache error shared across routines */
extern int far close();
extern int far farfree();
extern int far CacheFlush();
extern int far ChainRemove();

/* Close cache. Calls CacheFlush and ChainRemove. */
int far CacheClose(char far *cache)
{
    int result;  /* Value returned to the caller */
    char far *pagePtr;  /* Address of the index page */

    if ((CacheFlush(cache)) != 1) {
        close((*(int far *)(cache + 4)));
        ChainRemove(CacheFiles, cache);
        farfree(cache);
        return -1;
    }
    result = 1;
    pagePtr = (*(char far * far *)((*(char far * far *)(cache + 6)) + 4));
    for (; pagePtr; pagePtr = (*(char far * far *)pagePtr)) {
        if ((*(int far *)(pagePtr + 10)) == (*(int far *)(cache + 4))) {
            if (!(*(int far *)(pagePtr + 8))) {
                (*(int far *)(pagePtr + 10)) = -1;
                (*(long far *)(pagePtr + 12)) = -1L;
            } else {
                CacheError = 6;
                result = -1;
            }
        }
    }
    close((*(int far *)(cache + 4)));
    ChainRemove(CacheFiles, cache);
    farfree(cache);
    CacheError = 0;
    return result;
}
