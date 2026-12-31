/* Count the space added on the right side of a split. */

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record;  /* Record reference */
} LeafEntry;

typedef struct {
    int offset, length;  /* Displacement, Data length */
    long record, child;  /* Record reference, Child page reference */
} Branch;

#define LEAF(i) (((LeafEntry far *)(page + 16))[i])
#define BRANCH(i) (((Branch far *)(page + 16))[i])

extern int far IxKeySize();

/* Count the space added on the right side of a split. Calls IxKeySize. */
int far IxRightSize(void far *index, void far *key, char far *page, int insert,
                    register int slot)
{
    int size;  /* Value returned to the caller */

    if (*(long far *)page == -1L) {
        size = sizeof(LeafEntry);
        if (slot == insert) {
            if (!IxKeySize(index, key, page, slot))
                size += LEAF(slot).length;
        } else if (LEAF(slot - 1).offset != LEAF(slot).offset)
            size += LEAF(slot).length;
    } else {
        size = sizeof(Branch);
        if (slot == insert) {
            if (!IxKeySize(index, key, page, slot))
                size += BRANCH(slot).length;
        } else if (BRANCH(slot - 1).offset != BRANCH(slot).offset)
            size += BRANCH(slot).length;
    }
    return size;
}
