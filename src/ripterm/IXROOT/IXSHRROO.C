/* Replace the root with its remaining child. */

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
extern int far IxReleasePage();
extern Page far * far CacheRead();
extern int far CacheWrite();

/* Replace the root with its remaining child. Uses CacheRead and CacheWrite. */
int far IxShrinkRoot(Index far *index)
{
    int result;  /* Result from IxReleasePage */
    Page far *page;  /* Result from CacheRead */
    IndexFile far *file = index->file;  /* File reference */
    long root = file->root;  /* Root */

    if (!(page = CacheRead(file->cache, root))) {
        IxError = 6;
        IxErrorSite = 48;
        return -1;
    }
    if (!page->child) {
        file->root = 0;
        result = 1;
    } else {
        file->root = page->child;
        result = IxReleasePage(index, root, page);
    }
    file->levels--;
    if (CacheWrite(file->cache, page, 0) == -1 && result != -1) {
        IxError = 8;
        IxErrorSite = 48;
        return -1;
    }
    return result;
}
