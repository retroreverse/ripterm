/* Append the separator key from the parent page. */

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

typedef struct {
    char far *text;  /* Text buffer */
    int length;  /* Data length */
    long record;  /* Record reference */
    int kind;  /* Kind */
    long child;  /* Child page reference */
} Key;

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxMakeSlot();
extern int far IxParent();
extern Page far * far CacheRead();
extern int far CacheRelease();

/* Append the separator key from the parent page. Uses IxParent and CacheRelease. */
int far IxJoinParent(Index far *index, Page far *page, Page far *right)
{
    long number;  /* Entry number */
    Page far *parent;  /* Result from CacheRead */
    long cache = index->file->cache;  /* Passed to CacheRead */
    Key key;  /* Key code */

    if (IxParent(index, right->child, &number) == -1)
        return -1;
    if (!(parent = CacheRead(cache, number))) {
        IxError = 6;
        IxErrorSite = 35;
        return -1;
    }
    key.text = (char far *)parent + parent->slots.branch[0].offset;
    key.length = parent->slots.branch[0].length;
    key.record = parent->slots.branch[0].record;
    key.kind = 1;
    key.child = right->child;
    IxMakeSlot(index, &key, page, page->count);
    if (CacheRelease(cache, parent) == -1) {
        IxError = 9;
        IxErrorSite = 35;
        return -1;
    }
    return 1;
}
