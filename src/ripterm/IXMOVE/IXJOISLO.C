/* Make room for the keys from the next page. */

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

/* Make room for the keys from the next page. Calls IxKeyOffset. */
void far IxJoinSlots(Index far *index, Page far *left, Page far *right,
                     int count)
{
    int shift;  /* Shift */
    int last;  /* Last */
    char far *from, far *to;  /* From, Passed to memmove */
    int length;  /* Data length */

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
