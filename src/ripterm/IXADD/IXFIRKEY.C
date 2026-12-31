/* Start an index with a single leaf. */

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
extern Page *IxAllocPage(Index *, long *);
extern void IxInitLeaf(Page *, long, long, int);
extern int CacheWrite(void *, Page *, int);
extern int IxInsertPage(Index *, Key *, long, long, int);

/* Start an index with a single leaf. Uses IxAllocPage and IxInsertPage. */
int IxFirstKey(Index *index, Key *key)
{
    Page *page;  /* Result from IxAllocPage */
    long number;  /* Entry number */
    IndexFile *file = index->file;  /* File reference */

    if (!(page = IxAllocPage(index, &number))) {
        IxErrorSite = 22;
        return -1;
    }
    IxInitLeaf(page, 0L, 0L, file->size);
    if (CacheWrite(file->cache, page, 0) != 1) {
        IxError = 8;
        IxErrorSite = 22;
        return -1;
    }
    file->last = file->first = file->root = number;
    file->depth = 1;
    if (IxInsertPage(index, key, number, 0L, 0) != 1)
        return -1;
    return 1;
}
