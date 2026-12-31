/* Cache shrink. */

extern char CacheList[];
extern int CacheError;
extern int far farfree();
extern long far CacheVictim();
extern int far CacheUnlink();
extern int far ChainFind();

int far CacheShrink(long cache, int page)
{
    int i;
    long offset;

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
