/* Build a root over the linked pages. */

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
extern int far IxPromote();
extern int far IxNewRoot();
extern int far IxLink();
extern Page far * far CacheRead();
extern int far CacheRelease();

int far IxGrowRoot(Index far *index)
{
    long root;
    Page far *page;
    long child;
    int slot, result;
    IndexFile far *file = index->file;
    long cache = file->cache;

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
