/* Follow the index tree to the leaf and return the key position. */

typedef struct {
    int offset, length;
    long record;
} LeafEntry;

typedef struct {
    int offset, length;
    long record, child;
} Branch;

typedef struct {
    long child, next, prev;
    int count, used;
    union {
        LeafEntry leaf[1];
        Branch branch[1];
    } slot;
} Page;

typedef struct {
    int size;
    long root;
    char header[26];
    void *file;
} IndexFile;

typedef struct {
    void *next;
    IndexFile *owner;
    int (far *compare)(char *, int, char *, int);
    int flags;
    long page;
    int slot;
} Index;

extern int IxError, IxErrorSite;
extern Page *far CacheRead(void *, long);
extern int far CacheRelease(void *, Page *);

extern int far IxScanPage(Index *, char *, int, long, Page *, int *);

int far IxCheckKey(Index *index, char *key, int len, long record,
                   long *where, int *slot)
{
    long pos;
    Page *page;
    int entry;
    void *file;
    int order;

    file = index->owner->file;
    pos = index->owner->root;
    if (!pos) {
        IxError = 19;
        IxErrorSite = 20;
        return -1;
    }
    for (;;) {
        if (!(page = CacheRead(file, pos))) {
            IxError = 6;
            IxErrorSite = 20;
            return -1;
        }
        order = IxScanPage(index, key, len, record, page, &entry);
        if (page->child == -1L) {
            CacheRelease(file, page);
            if (!order) {
                *where = pos;
                *slot = entry;
                return 2;
            }
            *where = pos;
            *slot = entry;
            IxError = 21;
            IxErrorSite = 20;
            return 3;
        }
        if (!order)
            pos = page->slot.branch[entry].child;
        else if (!entry)
            pos = page->child;
        else
            pos = page->slot.branch[entry - 1].child;
        CacheRelease(file, page);
    }
}
