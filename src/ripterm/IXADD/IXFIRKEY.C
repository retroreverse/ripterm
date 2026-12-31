/* Start an index with a single leaf. */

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
extern Page *IxAllocPage(Index *, long *);
extern void IxInitLeaf(Page *, long, long, int);
extern int CacheWrite(void *, Page *, int);
extern int IxInsertPage(Index *, Key *, long, long, int);

int IxFirstKey(Index *index, Key *key)
{
    Page *page;
    long number;
    IndexFile *file = index->file;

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
