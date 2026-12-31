/* Join keys to the preceding page. */

typedef struct {
    int pageSize;  /* Page size */
    long root, last, links[2], freePage;  /* Root, Last, Links, Free page */
    int levels;  /* Levels */
    char info[8];  /* Info */
    long cache;  /* Cache */
} IndexFile;

typedef struct {
    long id;  /* Identifier */
    IndexFile far *file;  /* File reference */
} Index;

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record;  /* Record reference */
} LeafEntry;

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record, child;  /* Record reference, Child page reference */
} Branch;

typedef struct {
    long child, previous, next;  /* Child page reference, Previous, Link to the next entry */
    int count, start;  /* Element count, Starting position */
    union {
        LeafEntry leaf[1];  /* Leaf */
        Branch branch[1];  /* Branch */
    } slots;
} Page;

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxJoinLinks();
extern int far IxJoinSlots();
extern int far IxJoinData();
extern int far IxPackJoin();
extern int far IxJoinCounts();
extern Page far * far CacheRead();
extern int far CacheWrite();
extern int far CacheRelease();

/* Join keys to the preceding page. Uses CacheRead and CacheWrite. */
int far IxJoinPages(Index far *index, long number, int count)
{
    Page far *page;  /* Result from CacheRead */
    long adjacent;  /* Adjacent */
    Page far *other;  /* Result from CacheRead */
    long cache = index->file->cache;  /* Passed to CacheRead */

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
