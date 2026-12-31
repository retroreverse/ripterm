/* Copy a separator key to the parent page. */

typedef struct {
    int size;
    long root, count, first, last;
    char spare[4];
    int depth;
    char reserved[8];
    void *cache;
} IndexFile;

typedef struct {
    void *next;
    IndexFile *file;
    long record;
    int status;
    long page;
    int slot;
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

extern int IxError, IxErrorSite;
extern Page *CacheRead(void *, long);
extern int CacheRelease(void *, Page *);
extern int IxParent(Index *, long, long *);
extern int IxInsertPage(Index *, Key *, long, long, int);
extern int IxFindSlot(Index *, Key *, Page *, int *);

int IxPromote(Index *index, long page, Page *branch, long child,
              long parent, int slot, int *position)
{
    long number;
    Page *leaf;
    int status;
    void *cache = index->file->cache;
    Key key;

    if (IxParent(index, child, &number) == -1)
        return -1;
    if (!(leaf = CacheRead(cache, number))) {
        IxError = 6;
        IxErrorSite = 42;
        return -1;
    }
    key.text = (char *)leaf + leaf->key[0].offset;
    key.size = leaf->key[0].length;
    key.record = leaf->key[0].record;
    key.branch = 1;
    key.child = child;
    if ((status = IxInsertPage(index, &key, page, parent, slot)) == -1) {
        CacheRelease(cache, leaf);
        return -1;
    }
    if (CacheRelease(cache, leaf) == -1) {
        IxError = 9;
        IxErrorSite = 42;
        return -1;
    }
    IxFindSlot(index, &key, branch, position);
    return status;
}
