/* Move the last slots to the start of the adjoining page. */

#include <mem.h>

typedef struct {
    long child, previous, next;
    int count, freeSpace;
    char slots[1];
} Page;

void far IxMoveSlots(Page far *left, Page far *right, int count)
{
    int first;
    char far *from, far *to;

    if (left->child == -1L) {
        first = left->count - count;
        count <<= 3;
        from = left->slots + (first << 3);
        to = right->slots;
    } else {
        first = left->count - (count - 1);
        count = (count - 1) * 12;
        from = left->slots + first * 12;
        to = right->slots;
        right->child = *(long far *)(left->slots + (first - 1) * 12 + 8);
    }
    memmove(to, from, count);
}
