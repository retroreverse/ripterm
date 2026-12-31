/* Promote new children after a page split. */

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
extern int IxChildPage(Index *, Page *, int, int *, long *);
extern int IxChildSlot(Index *, Page *, int, long *);
extern int IxPromote(Index *, long, Page *, long, long, int, int *);
extern int IxLink(Index *, long, long *);

/* Handle insert child in the index tree. Uses CacheRead and IxLink. */
int IxInsertChild(Index *index, long number, int slot, long parent, int pos)
{
    Page *page;  /* Result from CacheRead */
    int first;  /* First */
    long child, stop;  /* Child page reference, Stop */
    void *cache = index->file->cache;  /* Passed to CacheRead */
    int status, result = 1;  /* Result from IxPromote, Value returned to the caller */

    if (!(page = CacheRead(cache, number))) {
        IxError = 6;
        IxErrorSite = 42;
        return -1;
    }
    if (IxChildPage(index, page, slot, &first, &child) == -1) {
        CacheRelease(cache, page);
        return -1;
    }
    if (IxChildSlot(index, page, first, &stop) == -1) {
        CacheRelease(cache, page);
        return -1;
    }
    while (child != stop) {
        if ((status = IxPromote(index, number, page, child,
                                parent, pos, &slot)) == -1) {
            CacheRelease(cache, page);
            return -1;
        }
        switch (status) {
        case 2: case 4: case 5:
            if (page->count <= slot) {
                number = page->next;
                if (CacheRelease(cache, page) == -1) {
                    IxError = 9;
                    IxErrorSite = 42;
                    return -1;
                }
                if (!(page = CacheRead(cache, number))) {
                    IxError = 6;
                    IxErrorSite = 42;
                    return -1;
                }
            }
            result = status;
        }
        if (IxLink(index, child, &child) == -1) {
            CacheRelease(cache, page);
            return -1;
        }
    }
    if (CacheRelease(cache, page) == -1) {
        IxError = 9;
        IxErrorSite = 42;
        return -1;
    }
    return result;
}
