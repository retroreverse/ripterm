/* Add a key and record number to the index. */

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

extern int IxOperation;  /* Index operation shared across routines */
extern int IxValid(Index *);
extern int IxValidFile(IndexFile *);
extern int IxKeyFits(int);
extern int IxFirstKey(Index *, Key *);
extern int IxInsert(Index *, Key *);

/* Add a key and record number to the index. Uses IxValid and IxInsert. */
int IxAdd(Index *index, char *text, int size, long record, int branch)
{
    Key key;  /* Key code */
    int status;  /* Result from IxFirstKey */

    IxOperation = 14;
    if (!IxValid(index) || !IxValidFile(index->file) || !IxKeyFits(size))
        return -1;
    key.text = text;
    key.size = size;
    key.record = record;
    key.branch = branch;
    if (!index->file->root)
        status = IxFirstKey(index, &key);
    else
        status = IxInsert(index, &key);
    return status;
}
