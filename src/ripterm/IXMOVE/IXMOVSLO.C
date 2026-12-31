/* Move the last slots to the start of the adjoining page. */

#include <mem.h>

typedef struct {
    long child, previous, next;  /* Child page reference, Previous, Link to the next entry */
    int count, freeSpace;  /* Element count, Free space */
    char slots[1];  /* Slots */
} Page;

/* Move the last slots to the start of the adjoining page. Calls memmove. */
void far IxMoveSlots(Page far *left, Page far *right, int count)
{
    int first;  /* First */
    char far *from, far *to;  /* From, Passed to memmove */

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
