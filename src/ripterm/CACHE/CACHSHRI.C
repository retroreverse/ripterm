/* Cache shrink. */

extern char CacheList[];  /* Cache list shared across routines */
extern int CacheError;  /* Cache error shared across routines */
extern int far farfree();
extern long far CacheVictim();
extern int far CacheUnlink();
extern int far ChainFind();

/* Release space from the page cache. */
int far CacheShrink(long cache, int page)
{
    int i;
    long offset;  /* Result from CacheVictim */

    if (!(ChainFind(CacheList, cache))) {
        CacheError = 1;
        return 0;
    }
    i = 0;
    while (i < page) {
        if (!(offset = CacheVictim(cache))) {
            break;
        }
        CacheUnlink(cache, offset);
        farfree(offset);
        i++;
    }
    CacheError = 0;
    return i;
}
