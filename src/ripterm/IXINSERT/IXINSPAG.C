/* Insert a key into an index page. */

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
    char *text;
    int size;
    long record;
    int branch;
    long child;
} Key;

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
extern int CacheWrite(void *, Page *, int);
extern int IxFindSlot(Index *, Key *, Page *, int *);
extern int IxCompareSlot(Index *, Key *, Page *, int *);
extern int IxKeySpace(Index *, Key *, Page *, int);
extern int IxParentKey(Index *, Key *, Page *, int);
extern int IxSplit(Index *, Key *, long, Page *, int, long, int);
extern int IxPutKey(Index *, Key *, long, Page *, int);

int IxInsertPage(Index *index, Key *key, long number, long parent, int pos)
{
    Page *page;
    int status, split, slot;
    void *cache = index->file->cache;

    if (!(page = CacheRead(cache, number))) {
        IxError = 6;
        IxErrorSite = 21;
        return -1;
    }
    if (!IxFindSlot(index, key, page, &slot)) {
        CacheRelease(cache, page);
        IxError = 18;
        IxErrorSite = 21;
        return -1;
    }
    if (page->child != -1 && !slot) {
        if (IxCompareSlot(index, key, page, &status) == -1) {
            CacheRelease(cache, page);
            return -1;
        }
        if (!status) {
            CacheRelease(cache, page);
            IxError = 18;
            IxErrorSite = 21;
            return -1;
        }
        if (status == -1)
            slot = -1;
    }
    if (page->child == -1 && IxKeySpace(index, key, page, slot) == 1) {
        CacheRelease(cache, page);
        IxError = 17;
        IxErrorSite = 21;
        return -1;
    }
    if ((split = IxParentKey(index, key, page, slot)) == -1) {
        CacheRelease(cache, page);
        return -1;
    }
    if (split == 1)
        status = IxSplit(index, key, number, page, slot, parent, pos);
    else
        status = IxPutKey(index, key, number, page, slot);
    if (CacheWrite(cache, page, 0) == -1 && status != -1) {
        IxError = 8;
        IxErrorSite = 21;
        return -1;
    }
    return status;
}
