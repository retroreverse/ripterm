/* Remove a key from the left page. */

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
extern int CacheWrite(void *, Page *, int);
extern void IxEraseSlot(Page *, int);

int IxTakeLeft(Index *index, long number, int slot)
{
    Page *page;
    void *cache = index->file->cache;

    if ((page = CacheRead(cache, number)) == 0) {
        IxError = 6;
        IxErrorSite = 29;
        return -1;
    }
    IxEraseSlot(page, slot);
    if (CacheWrite(cache, page, 0) == -1) {
        IxError = 8;
        IxErrorSite = 29;
        return -1;
    }
    return 1;
}
