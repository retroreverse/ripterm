/* Read the page link. */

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

int IxLink(Index *index, long number, long *result)
{
    Page *page;
    void *cache = index->file->cache;

    if ((page = CacheRead(cache, number)) == 0) {
        IxError = 6;
        IxErrorSite = 39;
        return -1;
    }
    *result = page->next;
    if (CacheRelease(cache, page) == -1) {
        IxError = 9;
        IxErrorSite = 39;
        return -1;
    }
    return 1;
}
