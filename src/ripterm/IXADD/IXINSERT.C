/* Insert a key and grow the root if necessary. */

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

extern int IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern int IxChild(Index *, long, long *);
extern int IxInsertPage(Index *, Key *, long, long, int);
extern int IxDescend(Index *, Key *, long, long, int);
extern int IxGrowRoot(Index *);

/* Insert a key and grow the root if necessary. Uses IxChild and IxGrowRoot. */
int IxInsert(Index *index, Key *key)
{
    IndexFile *file = index->file;  /* File reference */
    long child;  /* Child page reference */
    int status;  /* Result from IxInsertPage */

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
