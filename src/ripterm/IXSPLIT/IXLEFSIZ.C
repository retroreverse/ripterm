/* Count the space added on the left side of a split. */

typedef struct {
    int offset, length;
    long record;
} LeafEntry;

typedef struct {
    int offset, length;
    long record, child;
} Branch;

#define LEAF(i) (((LeafEntry far *)(page + 16))[i])
#define BRANCH(i) (((Branch far *)(page + 16))[i])

extern int far IxKeySize();

int far IxLeftSize(void far *index, char far *key, char far *page, int insert,
                   register int slot)
{
    int size;

    if (*(long far *)page == -1L) {
        size = sizeof(LeafEntry);
        if (slot == insert) {
            if (!IxKeySize(index, key, page, slot - 1))
                size += LEAF(slot - 1).length;
        } else if (LEAF(slot - 1).offset != LEAF(slot).offset)
            size += LEAF(slot - 1).length;
    } else {
        size = sizeof(Branch);
        if (slot == insert) {
            if (*(int far *)(page + 12) == slot)
                size += *(int far *)(key + 4);
            else if (!IxKeySize(index, key, page, slot))
                size += *(int far *)(key + 4);
        } else if (slot + 1 == insert) {
            if (!IxKeySize(index, key, page, slot))
                size += BRANCH(slot).length;
        } else if (BRANCH(slot).offset != BRANCH(slot + 1).offset)
            size += BRANCH(slot - 1).length;
    }
    return size;
}
