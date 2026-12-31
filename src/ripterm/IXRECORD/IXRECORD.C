/* Get the record number at the cursor. */

typedef struct {
    int size;
    long root, count, first, last;
    char spare[4];
    int depth;
    char reserved[8];
    void *cache;
} IndexFile;

typedef struct {
    void *next;
    IndexFile *file;
    long record;
    int status;
    long page;
    int slot;
} Index;

typedef struct {
    long child, prev, next;
    int count, level;
    struct {
        int offset, length;
        long record;
    } key[1];
} Page;

extern int IxError, IxErrorSite;
extern Page *CacheRead(void *, long);
extern int CacheRelease(void *, Page *);

int IxRecord(Index *index, long *record)
{
    Page *page;
    void *cache = index->file->cache;

    if (index->status != 1)
        return index->status;
    if (!(page = CacheRead(cache, index->page))) {
        IxError = 6;
        IxErrorSite = 13;
        return -1;
    }
    if (index->slot < 0 || index->slot >= page->count) {
        IxError = 16;
        IxErrorSite = 13;
        CacheRelease(cache, page);
        return -1;
    }
    *record = page->key[index->slot].record;
    if (CacheRelease(cache, page) == -1) {
        IxError = 9;
        IxErrorSite = 13;
        return -1;
    }
    return 1;
}
