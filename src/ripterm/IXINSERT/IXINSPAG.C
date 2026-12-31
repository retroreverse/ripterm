/* Insert a key into an index page. */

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
extern int CacheWrite(void *, Page *, int);
extern int IxFindSlot(Index *, Key *, Page *, int *);
extern int IxCompareSlot(Index *, Key *, Page *, int *);
extern int IxKeySpace(Index *, Key *, Page *, int);
extern int IxParentKey(Index *, Key *, Page *, int);
extern int IxSplit(Index *, Key *, long, Page *, int, long, int);
extern int IxPutKey(Index *, Key *, long, Page *, int);

/* Insert a key into an index page. Uses CacheRead and CacheWrite. */
int IxInsertPage(Index *index, Key *key, long number, long parent, int pos)
{
    Page *page;  /* Result from CacheRead */
    int status, split, slot;  /* Result from IxSplit, Result from IxParentKey, Slot number */
    void *cache = index->file->cache;  /* Passed to CacheRead */

    if (!(page = CacheRead(cache, number))) {
        IxError = 6;
        IxErrorSite = 21;
        return -1;
    }
    if (!IxFindSlot(index, key, page, &slot)) {
        CacheRelease(cache, page);
        IxError = 18;
        IxErrorSite = 21;
        return -1;
    }
    if (page->child != -1 && !slot) {
        if (IxCompareSlot(index, key, page, &status) == -1) {
            CacheRelease(cache, page);
            return -1;
        }
        if (!status) {
            CacheRelease(cache, page);
            IxError = 18;
            IxErrorSite = 21;
            return -1;
        }
        if (status == -1)
            slot = -1;
    }
    if (page->child == -1 && IxKeySpace(index, key, page, slot) == 1) {
        CacheRelease(cache, page);
        IxError = 17;
        IxErrorSite = 21;
        return -1;
    }
    if ((split = IxParentKey(index, key, page, slot)) == -1) {
        CacheRelease(cache, page);
        return -1;
    }
    if (split == 1)
        status = IxSplit(index, key, number, page, slot, parent, pos);
    else
        status = IxPutKey(index, key, number, page, slot);
    if (CacheWrite(cache, page, 0) == -1 && status != -1) {
        IxError = 8;
        IxErrorSite = 21;
        return -1;
    }
    return status;
}
