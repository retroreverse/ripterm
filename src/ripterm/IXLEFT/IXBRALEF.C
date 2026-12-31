/* Move keys to the left sibling to make room for an insertion. */

typedef struct {
    int size;  /* Storage size */
    long root, count, first, last;  /* Root, Element count, First, Last */
    char spare[4];  /* Spare */
    int depth;  /* Depth */
    char reserved[8];  /* Reserved */
    void *cache;  /* Cache */
} IndexFile;

typedef struct Index {
    struct Index *next;  /* Link to the next entry */
    IndexFile *file;  /* File reference */
    long record;  /* Record reference */
    int status;  /* Operation status */
    long page;  /* Page */
    int slot;  /* Slot number */
    int saved;  /* Saved */
    long savedPage;  /* Saved page */
    int savedSlot;  /* Saved slot */
} Index;

typedef struct {
    char *text;  /* Text buffer */
    int size;  /* Storage size */
    long record;  /* Record reference */
    int branch;  /* Branch */
    long child;  /* Child page reference */
} Key;

typedef struct {
    long child, prev, next;  /* Child page reference, Link to the preceding entry, Link to the next entry */
    int count, level;  /* Element count, Level */
    struct {
        int offset, length;  /* Displacement, Data length */
        long record;  /* Record reference */
    } key[1];
} Page;

extern int IxParentKey(Index *, Key *, Page *, int);
extern void IxEraseSlot(Page *, int);
extern int IxParent(Index *, long, long *);
extern int IxMakeSlot(Index *, Key *, Page *, int);
extern int IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern Page *CacheRead(void *, long);
extern int CacheRelease(void *, Page *);

/* Move keys to the left sibling to make room for an insertion. Called by IxMoveLeft. */
int IxBranchLeft(Index *index, Key *key, Page *page, int slot, Page *left)
{
    int result;  /* Value returned to the caller */
    long number;  /* Entry number */
    Page *leaf;  /* Result from CacheRead */
    void *cache = index->file->cache;  /* Passed to CacheRead */
    Key moved;  /* Moved */
    register int first;  /* First */
    int status;  /* Result from IxParentKey */

    result = 1;
    first = -1;
    while (first < slot) {
        if (IxParent(index, left->next, &number) == -1)
            return -1;
        if (!(leaf = CacheRead(cache, number))) {
            IxError = 6;
            IxErrorSite = 29;
            return -1;
        }
        moved.text = (char *)leaf + leaf->key[0].offset;
        moved.size = leaf->key[0].length;
        moved.record = leaf->key[0].record;
        moved.branch = key->branch;
        moved.child = page->child;
        if ((status = IxParentKey(index, &moved, left, left->count)) == -1) {
            CacheRelease(cache, leaf);
            return -1;
        }
        if (status == 1) {
            if (CacheRelease(cache, leaf) == -1) {
                IxError = 9;
                IxErrorSite = 29;
                return -1;
            }
            break;
        }
        if (IxMakeSlot(index, &moved, left, left->count) == -1) {
            CacheRelease(cache, leaf);
            return -1;
        }
        IxEraseSlot(page, -1);
        result = 4;
        slot--;
        if (CacheRelease(cache, leaf) == -1) {
            IxError = 9;
            IxErrorSite = 29;
            return -1;
        }
        if ((status = IxParentKey(index, key, page, slot)) == -1)
            return -1;
        if (!status) {
            if (IxMakeSlot(index, key, page, slot) == -1)
                return -1;
            result = 5;
            break;
        }
    }
    if (result != 5 && slot == -1) {
        if ((status = IxParentKey(index, key, left, left->count)) == -1)
            return -1;
        if (!status) {
            if (IxMakeSlot(index, key, left, left->count) == -1)
                return -1;
            result = 5;
        }
    }
    return result;
}
