/* Follow the index tree to the leaf and return the key position. */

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

extern int far IxScanPage(Index *, char *, int, long, Page *, int *);

/* Handle check key in the index tree. Uses CacheRead and CacheRelease. */
int far IxCheckKey(Index *index, char *key, int len, long record,
                   long *where, int *slot)
{
    long pos;  /* Current position */
    Page *page;  /* Result from CacheRead */
    int entry;  /* Entry */
    void *file;  /* Passed to CacheRead */
    int order;  /* Result from IxScanPage */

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
