/* Find the left end of the chain. */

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

int IxParent(Index *index, long number, long *result)
{
    Page *page;
    void *cache = index->file->cache;

    do {
        *result = number;
        if ((page = CacheRead(cache, *result)) == 0) {
            IxError = 6;
            IxErrorSite = 31;
            return -1;
        }
        number = page->child;
        if (CacheRelease(cache, page) == -1) {
            IxError = 9;
            IxErrorSite = 31;
            return -1;
        }
        if (number == -1L)
            return 1;
    } while (1);
}
