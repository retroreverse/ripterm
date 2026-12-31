/* Remove a child and rebalance the parent page if needed. */

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record;  /* Record reference */
} LeafEntry;

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record, child;  /* Record reference, Child page reference */
} Branch;

typedef struct {
    long child, next, prev;  /* Child page reference, Link to the next entry, Link to the preceding entry */
    int count, used;  /* Element count, Used */
    union {
        LeafEntry leaf[1];  /* Leaf */
        Branch branch[1];  /* Branch */
    } slot;
} Page;

typedef struct {
    int size;  /* Storage size */
    long root;  /* Root */
    char header[26];  /* Header */
    void *file;  /* File reference */
} IndexFile;

typedef struct {
    void *next;  /* Link to the next entry */
    IndexFile *owner;  /* Owner */
    int (far *compare)(char *, int, char *, int);  /* Compare callback */
    int flags;  /* Option bits */
    long page;  /* Page */
    int slot;  /* Slot number */
} Index;

extern int IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern Page *far CacheRead(void *, long);
extern int far CacheRelease(void *, Page *);

extern int far IxLeftSlot(Index *, Page *, int, int *);
extern int far IxRightSlot(Index *, Page *, int, long *);
extern void far IxEraseSlot(Page *, int);
extern int far IxReleasePage(Index *, long, Page *);
extern int far CacheWrite(void *, Page *, int);
extern int far IxBalance(Index *, long, int);

/* Remove a child and rebalance the parent page if needed. Uses CacheRead and IxBalance. */
int far IxRemoveChild(Index *index, long pos, int slot, long parent, int level)
{
    Page *page;  /* Result from CacheRead */
    int left;  /* Left */
    long child, right;  /* Child page reference, Right */
    void *file;  /* Passed to CacheRead */
    int status;  /* Value returned to the caller */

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
