/* Return the number of keys on the page. */

typedef struct {
    char header[32];
    void *cache;
} IndexFile;

typedef struct {
    void *next;
    IndexFile *file;
} Index;

typedef struct {
    long child, prev, next;
    int count, level;
} Page;

extern int IxError, IxErrorSite;
extern Page *CacheRead(void *, long);
extern int CacheRelease(void *, Page *);

int IxNeighbor(Index *index, long number, int *result)
{
    Page *page;
    void *cache = index->file->cache;

    if ((page = CacheRead(cache, number)) == 0) {
        IxError = 6;
        IxErrorSite = 41;
        return -1;
    }
    *result = page->count;
    if (CacheRelease(cache, page) == -1) {
        IxError = 9;
        IxErrorSite = 41;
        return -1;
    }
    return 1;
}
