/* Copy key strings to the adjoining page. */

#include <mem.h>

typedef struct {
    int pageSize;
    long root, last, links[2], freePage;
    int levels;
    char info[8];
    long cache;
} IndexFile;

typedef struct {
    long id;
    IndexFile far *file;
} Index;

typedef struct {
    int offset, length;
    long record;
} LeafEntry;

typedef struct {
    int offset, length;
    long record, child;
} Branch;

typedef struct {
    long child, previous, next;
    int count, start;
    union {
        LeafEntry leaf[1];
        Branch branch[1];
    } slots;
} Page;

extern int far IxKeyOffset();

void far IxCopyData(Index far *index, Page far *left, Page far *right,
                    int count)
{
    int first, last, length;
    int slots;
    char far *from, far *to;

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
