/* Replace the root with its remaining child. */

typedef struct {
    int pageSize;
    long root, last, links[2], freePage;
    int levels;
    char info[8];
    long cache;
} IndexFile;

typedef struct {
    long id;
    IndexFile far *file;
} Index;

typedef struct {
    int offset, length;
    long record;
} LeafEntry;

typedef struct {
    int offset, length;
    long record, child;
} Branch;

typedef struct {
    long child, previous, next;
    int count, start;
    union {
        LeafEntry leaf[1];
        Branch branch[1];
    } slots;
} Page;

extern int IxError;
extern int IxErrorSite;
extern int far IxReleasePage();
extern Page far * far CacheRead();
extern int far CacheWrite();

int far IxShrinkRoot(Index far *index)
{
    int result;
    Page far *page;
    IndexFile far *file = index->file;
    long root = file->root;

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
