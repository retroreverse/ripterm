/* Compare two keys selected by page and slot. */

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record;  /* Record reference */
} LeafEntry;

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record, child;  /* Record reference, Child page reference */
} Branch;

typedef struct {
    long child, next, prev;  /* Child page reference, Link to the next entry, Link to the preceding entry */
    int count, used;  /* Element count, Used */
    union {
        LeafEntry leaf[1];  /* Leaf */
        Branch branch[1];  /* Branch */
    } slot;
} Page;

typedef struct {
    char header[32];  /* Header */
    void *file;  /* File reference */
} IndexFile;

typedef struct {
    void *next;  /* Link to the next entry */
    IndexFile *owner;  /* Owner */
    int (far *compare)(char *, int, char *, int);  /* Compare callback */
    int flags;  /* Option bits */
    long page;  /* Page */
    int slot;  /* Slot number */
} Index;

/* Compare two keys selected by page and slot. Calls compare. */
int far IxKeyOffset(Index *index, Page *a, int i, Page *b, int j)
{
    char *left, *right;  /* Passed to compare, Right */
    int len, size;  /* Data length, Storage size */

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
