/* See whether a neighbor shares the key at this slot. */

#define LEAF(i) (*(int far *)(page + 16 + (i) * 8))
#define BRANCH(i) (*(int far *)(page + 16 + (i) * 12))

/* Handle close gap in the index tree. Called by IxEraseSlot. */
int far IxCloseGap(char far *page, int slot)
{
    if (*(long far *)page == -1L) {
        if (slot > 0 && LEAF(slot) == LEAF(slot - 1))
            return 1;
        if (*(int far *)(page + 12) - 1 > slot && LEAF(slot) == LEAF(slot + 1))
            return 1;
    } else {
        if (slot > 0 && BRANCH(slot) == BRANCH(slot - 1))
            return 1;
        if (*(int far *)(page + 12) - 1 > slot &&
            BRANCH(slot) == BRANCH(slot + 1))
            return 1;
    }
    return 0;
}
