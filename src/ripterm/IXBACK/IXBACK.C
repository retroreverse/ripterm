/* Move to the preceding key. */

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
extern int IxTail(Index *);

int IxBack(Index *index)
{
    Page *page;
    long saved;
    void *cache = index->file->cache;

    if (index->status == -2)
        return -2;
    if (index->status == -3)
        return IxTail(index);
    if (!(page = CacheRead(cache, index->page))) {
        IxError = 6;
        IxErrorSite = 17;
        return -1;
    }
    if (!index->slot) {
        saved = index->page;
        index->page = page->prev;
        index->slot = -1;
    } else
        index->slot--;
    CacheRelease(cache, page);

    if (!index->page) {
        index->status = -2;
        index->page = -1;
        index->slot = -1;
        return -2;
    }
    if (index->slot == -1) {
        if (!(page = CacheRead(cache, index->page))) {
            IxError = 6;
            IxErrorSite = 17;
            index->page = saved;
            index->slot = 0;
            return -1;
        }
        index->slot = page->count - 1;
        CacheRelease(cache, page);
    }
    return 1;
}
