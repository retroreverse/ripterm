/* Make room for the keys from the next page. */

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

void far IxJoinSlots(Index far *index, Page far *left, Page far *right,
                     int count)
{
    int shift;
    int last;
    char far *from, far *to;
    int length;

    if (left->count > 0) {
        last = left->count - 1;
        if (right->child == -1L) {
            from = (char far *)left + left->slots.leaf[0].offset;
            length = left->slots.leaf[last].offset -
                     left->slots.leaf[0].offset +
                         left->slots.leaf[last].length;
            shift = right->slots.leaf[count - 1].offset -
                    right->slots.leaf[0].offset +
                    right->slots.leaf[count - 1].length;
            if (IxKeyOffset(index, right, 0, left, last) == 1)
                shift -= right->slots.leaf[0].length;
        } else {
            from = (char far *)left + left->slots.branch[0].offset;
            if (count > 1) {
                length = left->slots.branch[last].offset -
                         left->slots.branch[0].offset +
                         left->slots.branch[last].length;
                shift = right->slots.branch[count - 2].offset -
                        right->slots.branch[0].offset +
                        right->slots.branch[count - 2].length;
                if (IxKeyOffset(index, right, 0, left, last) == 1)
                    shift -= right->slots.branch[0].length;
            } else {
                shift = 0;
                length = 0;
            }
        }
        to = from - shift;
        memmove(to, from, length);
        if (left->child == -1L) {
            for (count = 0; count <= last; count++)
                left->slots.leaf[count].offset -= shift;
        } else {
            for (count = 0; count <= last; count++)
                left->slots.branch[count].offset -= shift;
        }
    }
}
