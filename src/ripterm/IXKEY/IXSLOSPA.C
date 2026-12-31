/* Index slot space. */

extern int far IxKeySize();

/* Handle slot space in the index tree. Calls IxKeySize. */
int far IxSlotSpace(long index, long page, char far *key, int slot, char far
    *size)
{
    if ((*(int far *)(key + 12)) > slot) {
        (*(int far *)size) = (*(int far *)(key + ((*(long far *)key) == (-1L)
            ? slot << 3 : slot * 12) + 16));
        if ((IxKeySize(index, page, key, slot)) == 1) {
            return 1;
        }
    }
    if (slot > 0) {
        (*(int far *)size) = (*(int far *)(key + ((*(long far *)key) == (-1L)
            ? (slot - 1) << 3 : (slot - 1) * 12) + 16));
        if ((IxKeySize(index, page, key, slot - 1)) == 1) {
            return 1;
        }
    }
    return 0;
}
