/* Add a key and record number to the index. */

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

extern int IxOperation;
extern int IxValid(Index *);
extern int IxValidFile(IndexFile *);
extern int IxKeyFits(int);
extern int IxFirstKey(Index *, Key *);
extern int IxInsert(Index *, Key *);

int IxAdd(Index *index, char *text, int size, long record, int branch)
{
    Key key;
    int status;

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
