/* Insert a key and grow the root if necessary. */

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

extern int IxError, IxErrorSite;
extern int IxChild(Index *, long, long *);
extern int IxInsertPage(Index *, Key *, long, long, int);
extern int IxDescend(Index *, Key *, long, long, int);
extern int IxGrowRoot(Index *);

int IxInsert(Index *index, Key *key)
{
    IndexFile *file = index->file;
    long child;
    int status;

    if (IxChild(index, file->root, &child) == -1)
        return -1;
    if (child == -1) {
        if ((status = IxInsertPage(index, key, file->root, 0L, 0)) == -1)
            return -1;
    } else {
        if (!child) {
            IxError = 20;
            IxErrorSite = 21;
            return -1;
        }
        if ((status = IxDescend(index, key, file->root, 0L, 0)) == -1)
            return -1;
    }
    switch (status) {
    case 2: case 4: case 5:
        if (IxGrowRoot(index) == -1)
            return -1;
    }
    return 1;
}
