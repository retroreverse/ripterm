/* Build a root over the linked pages. */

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

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxPromote();
extern int far IxNewRoot();
extern int far IxLink();
extern Page far * far CacheRead();
extern int far CacheRelease();

/* Build a root over the linked pages. Uses IxNewRoot and CacheRelease. */
int far IxGrowRoot(Index far *index)
{
    long root;  /* Root */
    Page far *page;  /* Result from CacheRead */
    long child;  /* Child page reference */
    int slot, result;  /* Slot number, Result from IxPromote */
    IndexFile far *file = index->file;  /* File reference */
    long cache = file->cache;  /* Passed to CacheRead */

    do {
        child = file->root;
        if (IxNewRoot(index) == -1)
            return -1;
        if (IxLink(index, child, &child) == -1) {
            IxErrorSite = 38;
            return -1;
        }
        root = file->root;
        if (!(page = CacheRead(cache, root))) {
            IxError = 6;
            IxErrorSite = 38;
            return -1;
        }
        while (child) {
            if ((result = IxPromote(index, root, page, child, 0L, 0,
                                    &slot)) == -1 ||
                (result == 2 && IxLink(index, root, &root) == -1) ||
                IxLink(index, child, &child) == -1) {
                CacheRelease(cache, page);
                IxErrorSite = 38;
                return -1;
            }
        }
        if (CacheRelease(cache, page) == -1) {
            IxError = 9;
            IxErrorSite = 38;
            return -1;
        }
    } while (file->root != root);
    return 1;
}
