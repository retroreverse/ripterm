/* Join keys to the preceding page. */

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
extern int far IxJoinLinks();
extern int far IxJoinSlots();
extern int far IxJoinData();
extern int far IxPackJoin();
extern int far IxJoinCounts();
extern Page far * far CacheRead();
extern int far CacheWrite();
extern int far CacheRelease();

int far IxJoinPages(Index far *index, long number, int count)
{
    Page far *page;
    long adjacent;
    Page far *other;
    long cache = index->file->cache;

    if (!count)
        return 1;

    if (!(page = CacheRead(cache, number))) {
        IxError = 6;
        IxErrorSite = 35;
        return -1;
    }
    adjacent = page->previous;
    if (!(other = CacheRead(cache, adjacent))) {
        CacheRelease(cache, page);
        IxError = 6;
        IxErrorSite = 35;
        return -1;
    }
    if (IxJoinLinks(index, other, page, count) == -1) {
        CacheRelease(cache, other);
        CacheRelease(cache, page);
        return -1;
    }
    IxJoinSlots(index, other, page, count);
    IxJoinData(index, other, page, count);
    IxPackJoin(index, page, count);
    if (page->child == -1L)
        IxJoinCounts(index, other, number, page, count);
    if (CacheWrite(cache, other, 0) == -1) {
        CacheWrite(cache, page, 0);
        IxError = 8;
        IxErrorSite = 35;
        return -1;
    }
    if (CacheWrite(cache, page, 0) == -1) {
        IxError = 8;
        IxErrorSite = 35;
        return -1;
    }
    return 1;
}
