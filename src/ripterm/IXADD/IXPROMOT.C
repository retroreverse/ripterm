/* Copy a separator key to the parent page. */

typedef struct {
    int size;  /* Storage size */
    long root, count, first, last;  /* Root, Element count, First, Last */
    char spare[4];  /* Spare */
    int depth;  /* Depth */
    char reserved[8];  /* Reserved */
    void *cache;  /* Cache */
} IndexFile;

typedef struct {
    void *next;  /* Link to the next entry */
    IndexFile *file;  /* File reference */
    long record;  /* Record reference */
    int status;  /* Operation status */
    long page;  /* Page */
    int slot;  /* Slot number */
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

extern int IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern Page *CacheRead(void *, long);
extern int CacheRelease(void *, Page *);
extern int IxParent(Index *, long, long *);
extern int IxInsertPage(Index *, Key *, long, long, int);
extern int IxFindSlot(Index *, Key *, Page *, int *);

/* Copy a separator key to the parent page. Uses IxParent and IxFindSlot. */
int IxPromote(Index *index, long page, Page *branch, long child,
              long parent, int slot, int *position)
{
    long number;  /* Entry number */
    Page *leaf;  /* Result from CacheRead */
    int status;  /* Result from IxInsertPage */
    void *cache = index->file->cache;  /* Passed to CacheRead */
    Key key;  /* Base address for indexed access */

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
