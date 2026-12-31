/* Copy key strings to the adjoining page. */

#include <mem.h>

typedef struct {
    int pageSize;  /* Page size */
    long root, last, links[2], freePage;  /* Root, Last, Links, Free page */
    int levels;  /* Levels */
    char info[8];  /* Info */
    long cache;  /* Cache */
} IndexFile;

typedef struct {
    long id;  /* Identifier */
    IndexFile far *file;  /* File reference */
} Index;

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record;  /* Record reference */
} LeafEntry;

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record, child;  /* Record reference, Child page reference */
} Branch;

typedef struct {
    long child, previous, next;  /* Child page reference, Previous, Link to the next entry */
    int count, start;  /* Element count, Starting position */
    union {
        LeafEntry leaf[1];  /* Leaf */
        Branch branch[1];  /* Branch */
    } slots;
} Page;

extern int far IxKeyOffset();

/* Copy key strings to the adjoining page. Calls IxKeyOffset. */
void far IxCopyData(Index far *index, Page far *left, Page far *right,
                    int count)
{
    int first, last, length;  /* First, Last, Data length */
    int slots;  /* Slots */
    char far *from, far *to;  /* From, Passed to memmove */

    if (left->child == -1L) {
        slots = count;
        first = left->count - count;
        last = left->count - 1;
        from = (char far *)left + left->slots.leaf[first].offset;
        if (right->count > 0 &&
            IxKeyOffset(index, left, last, right, slots) == 1)
            length = left->slots.leaf[last].offset -
                     left->slots.leaf[first].offset;
        else
            length = index->file->pageSize - left->slots.leaf[first].offset;
    } else {
        slots = count - 1;
        first = left->count - (count - 1);
        last = left->count - 1;
        from = (char far *)left + left->slots.branch[first].offset;
        if (!slots)
            length = 0;
        else if (right->count > 0 &&
                 IxKeyOffset(index, left, last, right, slots) == 1)
            length = left->slots.branch[last].offset -
                     left->slots.branch[first].offset;
        else
            length = index->file->pageSize - left->slots.branch[first].offset;
    }
    right->start -= length;
    to = (char far *)right + right->start;
    memmove(to, from, length);
}
