/* Promote new children after a page split. */

typedef struct {
    int size;
    long root, count, first, last;
    char spare[4];
    int depth;
    char reserved[8];
    void *cache;
} IndexFile;

typedef struct {
    void *next;
    IndexFile *file;
    long record;
    int status;
    long page;
    int slot;
} Index;

typedef struct {
    char *text;
    int size;
    long record;
    int branch;
    long child;
} Key;

typedef struct {
    long child, prev, next;
    int count, level;
    struct {
        int offset, length;
        long record;
    } key[1];
} Page;

extern int IxError, IxErrorSite;
extern Page *CacheRead(void *, long);
extern int CacheRelease(void *, Page *);
extern int IxChildPage(Index *, Page *, int, int *, long *);
extern int IxChildSlot(Index *, Page *, int, long *);
extern int IxPromote(Index *, long, Page *, long, long, int, int *);
extern int IxLink(Index *, long, long *);

int IxInsertChild(Index *index, long number, int slot, long parent, int pos)
{
    Page *page;
    int first;
    long child, stop;
    void *cache = index->file->cache;
    int status, result = 1;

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
