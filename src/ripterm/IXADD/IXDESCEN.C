/* Follow a key down to its leaf and handle splits. */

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
extern long IxFollow(Index *, Key *, long, int *);
extern int IxInsertChild(Index *, long, int, long, int);

int IxDescend(Index *index, Key *key, long page, long parent, int slot)
{
    int pos;
    long next, child;
    int status;

    if ((next = IxFollow(index, key, page, &pos)) == -1)
        return -1;
    if (IxChild(index, next, &child) == -1)
        return -1;
    if (child == -1) {
        if ((status = IxInsertPage(index, key, next, page, pos)) == -1)
            return -1;
    } else {
        if (!child) {
            IxError = 20;
            IxErrorSite = 21;
            return -1;
        }
        if ((status = IxDescend(index, key, next, page, pos)) == -1)
            return -1;
    }
    switch (status) {
    case 2: case 4: case 5:
        status = IxInsertChild(index, page, pos, parent, slot);
    }
    return status;
}
