/* Remove a child and rebalance the parent page if needed. */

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

extern int far IxLeftSlot(Index *, Page *, int, int *);
extern int far IxRightSlot(Index *, Page *, int, long *);
extern void far IxEraseSlot(Page *, int);
extern int far IxReleasePage(Index *, long, Page *);
extern int far CacheWrite(void *, Page *, int);
extern int far IxBalance(Index *, long, int);

int far IxRemoveChild(Index *index, long pos, int slot, long parent, int level)
{
    Page *page;
    int left;
    long child, right;
    void *file;
    int status;

    file = index->owner->file;
    if (!(page = CacheRead(file, pos))) {
        IxError = 6;
        IxErrorSite = 46;
        return -1;
    }
    if (IxLeftSlot(index, page, slot, &left) == -1 ||
        IxRightSlot(index, page, left, &right) == -1) {
        CacheRelease(file, page);
        return -1;
    }
    if (left == -1)
        child = page->child;
    else
        child = page->slot.branch[left].child;
    while (child != right) {
        if (page->count <= left)
            break;
        IxEraseSlot(page, left);
        if (left == -1)
            child = page->child;
        else
            child = page->slot.branch[left].child;
    }

    status = 1;
    if (!parent) {
        if (!page->count)
            status = 3;
    } else if (page->count == -1) {
        if (IxReleasePage(index, pos, page) == -1) {
            CacheRelease(file, page);
            return -1;
        }
        status = 3;
    }
    if (CacheWrite(file, page, 0) == -1) {
        IxError = 8;
        IxErrorSite = 46;
        return -1;
    }
    if (parent && status == 1)
        return IxBalance(index, parent, level);
    return status;
}
