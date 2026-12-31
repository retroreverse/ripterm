/* Take a free page or extend the index. */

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
extern Page far * far CacheRead();
extern Page far * far CacheNew();
extern int far CacheWrite();

/* Handle allocate page in the index tree. Uses CacheNew and CacheRead. */
Page far * far IxAllocPage(Index far *index, long far *number)
{
    IndexFile far *file;  /* File reference */
    Page far *page;  /* Result from CacheNew */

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
