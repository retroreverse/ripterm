/* Move to the preceding key. */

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
extern int IxTail(Index *);

/* Move to the preceding key. Uses IxTail and CacheRelease. */
int IxBack(Index *index)
{
    Page *page;  /* Result from CacheRead */
    long saved;
    void *cache = index->file->cache;  /* Passed to CacheRead */

    if (index->status == -2)
        return -2;
    if (index->status == -3)
        return IxTail(index);
    if (!(page = CacheRead(cache, index->page))) {
        IxError = 6;
        IxErrorSite = 17;
        return -1;
    }
    if (!index->slot) {
        saved = index->page;
        index->page = page->prev;
        index->slot = -1;
    } else
        index->slot--;
    CacheRelease(cache, page);

    if (!index->page) {
        index->status = -2;
        index->page = -1;
        index->slot = -1;
        return -2;
    }
    if (index->slot == -1) {
        if (!(page = CacheRead(cache, index->page))) {
            IxError = 6;
            IxErrorSite = 17;
            index->page = saved;
            index->slot = 0;
            return -1;
        }
        index->slot = page->count - 1;
        CacheRelease(cache, page);
    }
    return 1;
}
