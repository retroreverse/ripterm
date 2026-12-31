/* Move keys to the next page. */

typedef struct {
    int pageSize;
    long root, last, links[2], freePage;
    int levels;
    char info[8];
    long cache;
} IndexFile;

typedef struct {
    long id;
    IndexFile far *file;
} Index;

typedef struct {
    int offset, length;
    long record;
} LeafEntry;

typedef struct {
    int offset, length;
    long record, child;
} Branch;

typedef struct {
    long child, previous, next;
    int count, start;
    union {
        LeafEntry leaf[1];
        Branch branch[1];
    } slots;
} Page;

extern int IxError;
extern int IxErrorSite;
extern int far IxMoveLinks();
extern int far IxMoveSlots();
extern int far IxMoveData();
extern int far IxPackPage();
extern int far IxFixCounts();
extern Page far * far CacheRead();
extern int far CacheWrite();
extern int far CacheRelease();

int far IxMoveKeys(Index far *index, long number, int count)
{
    Page far *page;
    long adjacent;
    Page far *other;
    long cache = index->file->cache;

    if (!count)
        return 1;

    if (!(page = CacheRead(cache, number))) {
        IxError = 6;
        IxErrorSite = 34;
        return -1;
    }
    adjacent = page->next;
    if (!(other = CacheRead(cache, adjacent))) {
        CacheRelease(cache, page);
        IxError = 6;
        IxErrorSite = 34;
        return -1;
    }
    if (page->child == -1L) {
        if (other->count &&
                IxMoveLinks(index, adjacent, other, count) == -1) {
            CacheRelease(cache, other);
            CacheRelease(cache, page);
            return -1;
        }
    } else if (other->count != -1 &&
               IxMoveLinks(index, adjacent, other, count) == -1) {
        CacheRelease(cache, other);
        CacheRelease(cache, page);
        return -1;
    }
    IxMoveSlots(page, other, count);
    IxMoveData(index, page, other, count);
    IxPackPage(index, page, count);
    if (page->child == -1L)
        IxFixCounts(index, number, page);
    if (CacheWrite(cache, other, 0) == -1) {
        CacheWrite(cache, page, 1);
        IxError = 8;
        IxErrorSite = 34;
        return -1;
    }
    if (CacheWrite(cache, page, 0) == -1) {
        IxError = 8;
        IxErrorSite = 34;
        return -1;
    }
    return 1;
}
