/* Move keys to the left sibling to make room for an insertion. */

typedef struct {
    int size;
    long root, count, first, last;
    char spare[4];
    int depth;
    char reserved[8];
    void *cache;
} IndexFile;

typedef struct Index {
    struct Index *next;
    IndexFile *file;
    long record;
    int status;
    long page;
    int slot;
    int saved;
    long savedPage;
    int savedSlot;
} Index;

typedef struct {
    char *text;
    int size;
    long record;
    int branch;
    long child;
} Key;

typedef struct {
    long child, prev, next;
    int count, level;
    struct {
        int offset, length;
        long record;
    } key[1];
} Page;

extern int IxParentKey(Index *, Key *, Page *, int);
extern void IxEraseSlot(Page *, int);
extern int IxParent(Index *, long, long *);
extern int IxMakeSlot(Index *, Key *, Page *, int);
extern int IxError, IxErrorSite;
extern Page *CacheRead(void *, long);
extern int CacheRelease(void *, Page *);

int IxBranchLeft(Index *index, Key *key, Page *page, int slot, Page *left)
{
    int result;
    long number;
    Page *leaf;
    void *cache = index->file->cache;
    Key moved;
    register int first;
    int status;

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
