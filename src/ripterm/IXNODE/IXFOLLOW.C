/* Choose the branch for a key. */

typedef struct {
    char header[32];
    void *cache;
} IndexFile;

typedef struct {
    void *next;
    IndexFile *file;
} Index;

typedef struct {
    char *text;
    int size;
    long record;
} Key;

typedef struct {
    char key[8];
    long child;
} Branch;

typedef struct {
    long child, prev, next;
    int count, level;
    Branch entries[1];
} Page;

extern int IxError, IxErrorSite;
extern Page *CacheRead(void *, long);
extern int CacheRelease(void *, Page *);
extern int IxScanPage(Index *, char *, int, long, Page *, int *);

long IxFollow(Index *index, Key *key, long number, int *slot)
{
    Page *page;
    long child;
    int status;
    void *cache = index->file->cache;

    if ((page = CacheRead(cache, number)) == 0) {
        IxError = 6;
        IxErrorSite = 30;
        return -1;
    }
    status = IxScanPage(index, key->text, key->size, key->record, page, slot);
    if (status) {
        --*slot;
        if (*slot == -1)
            child = page->child;
        else
            child = page->entries[*slot].child;
    } else
        child = page->entries[*slot].child;
    if (CacheRelease(cache, page) == -1) {
        IxError = 9;
        IxErrorSite = 30;
        return -1;
    }
    return child;
}
