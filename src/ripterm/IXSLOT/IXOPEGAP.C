/* Open a slot and enter the new key information. */

typedef struct {
    int offset, length;
    long record;
} LeafEntry;
typedef struct {
    LeafEntry key;
    long child;
} Branch;
extern void far *memmove();
#define LEAF(i) (((LeafEntry far *)(page + 16))[i])
#define BRANCH(i) (((Branch far *)(page + 16))[i])

void far IxOpenGap(char far *key, char far *page, int slot, int offset)
{
    int width;
    char far *start;
    char far *dest;
    register int length;

    if ((*(long far *)page) == -1L) {
        width = sizeof(LeafEntry);
        start = page + (slot << 3) + 16;
    } else {
        width = sizeof(Branch);
        start = page + (slot * 12) + 16;
    }
    dest = start + width;
    length = ((*(int far *)(page + 12)) - slot) * width;
    if (width == sizeof(LeafEntry))
        memmove((LeafEntry far *)dest, (LeafEntry far *)start, length);
    else
        memmove((Branch far *)dest, (Branch far *)start, length);

    if (*(long far *)page == -1L) {
        LEAF(slot).offset = offset;
        LEAF(slot).length = *(int far *)(key + 4);
        LEAF(slot).record = *(long far *)(key + 6);
    } else {
        BRANCH(slot).key.offset = offset;
        BRANCH(slot).key.length = *(int far *)(key + 4);
        BRANCH(slot).key.record = *(long far *)(key + 6);
        BRANCH(slot).child = *(long far *)(key + 12);
    }
    (*(int far *)(page + 12))++;
}
