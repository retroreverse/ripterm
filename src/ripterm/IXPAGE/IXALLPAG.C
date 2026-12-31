/* Take a free page or extend the index. */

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
extern Page far * far CacheRead();
extern Page far * far CacheNew();
extern int far CacheWrite();

Page far * far IxAllocPage(Index far *index, long far *number)
{
    IndexFile far *file;
    Page far *page;

    IxErrorSite = 23;
    file = index->file;
    if (!file->freePage) {
        if (!(page = CacheNew(file->cache, file->last + 1))) {
            IxError = 7;
            return 0;
        }
        file->last++;
        *number = file->last;
        if (CacheWrite(file->cache, page, 1) == -1) {
            IxError = 8;
            return 0;
        }
        if (!(page = CacheRead(file->cache, *number))) {
            IxError = 6;
            return 0;
        }
    } else {
        if (!(page = CacheRead(file->cache, file->freePage))) {
            IxError = 6;
            return 0;
        }
        *number = file->freePage;
        file->freePage = page->previous;
    }
    return page;
}
