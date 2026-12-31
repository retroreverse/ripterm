/* Get the record number at the cursor. */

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

/* Get the record number at the cursor. Calls CacheRead and CacheRelease. */
int IxRecord(Index *index, long *record)
{
    Page *page;  /* Result from CacheRead */
    void *cache = index->file->cache;  /* Passed to CacheRead */

    if (index->status != 1)
        return index->status;
    if (!(page = CacheRead(cache, index->page))) {
        IxError = 6;
        IxErrorSite = 13;
        return -1;
    }
    if (index->slot < 0 || index->slot >= page->count) {
        IxError = 16;
        IxErrorSite = 13;
        CacheRelease(cache, page);
        return -1;
    }
    *record = page->key[index->slot].record;
    if (CacheRelease(cache, page) == -1) {
        IxError = 9;
        IxErrorSite = 13;
        return -1;
    }
    return 1;
}
