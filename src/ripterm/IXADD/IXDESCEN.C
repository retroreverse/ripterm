/* Follow a key down to its leaf and handle splits. */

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
extern long IxFollow(Index *, Key *, long, int *);
extern int IxInsertChild(Index *, long, int, long, int);

/* Handle descend in the index tree. Uses IxFollow and IxInsertChild. */
int IxDescend(Index *index, Key *key, long page, long parent, int slot)
{
    int pos;  /* Current position */
    long next, child;  /* Result from IxFollow, Child page reference */
    int status;  /* Result from IxInsertPage */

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
