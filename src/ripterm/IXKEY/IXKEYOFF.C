/* Compare two keys selected by page and slot. */

typedef struct {
    int offset, length;
    long record;
} LeafEntry;

typedef struct {
    int offset, length;
    long record, child;
} Branch;

typedef struct {
    long child, next, prev;
    int count, used;
    union {
        LeafEntry leaf[1];
        Branch branch[1];
    } slot;
} Page;

typedef struct {
    char header[32];
    void *file;
} IndexFile;

typedef struct {
    void *next;
    IndexFile *owner;
    int (far *compare)(char *, int, char *, int);
    int flags;
    long page;
    int slot;
} Index;

int far IxKeyOffset(Index *index, Page *a, int i, Page *b, int j)
{
    char *left, *right;
    int len, size;

    if (a->child == -1L) {
        left = (char *)a + a->slot.leaf[i].offset;
        len = a->slot.leaf[i].length;
    } else {
        left = (char *)a + a->slot.branch[i].offset;
        len = a->slot.branch[i].length;
    }
    if (b->child == -1L) {
        right = (char *)b + b->slot.leaf[j].offset;
        size = b->slot.leaf[j].length;
    } else {
        right = (char *)b + b->slot.branch[j].offset;
        size = b->slot.branch[j].length;
    }
    if (!index->compare(left, len, right, size))
        return 1;
    return 0;
}
