/* Index divide. */

extern int far IxSplitLeft();
extern int far IxSplitRight();
extern int far IxEntrySize();
extern int far IxKeySize();

/* Handle divide in the index tree. Uses IxEntrySize and IxSplitLeft. */
void far IxDivide(char far *index, char far *page, long key, char far *slot,
    int size, long offset, int record)
{
    int value, pos;  /* Result from IxEntrySize */
    int temp;

    value = IxEntrySize(slot, 0, size - 1);
    if ((*(long far *)slot) == (-1L)) {
        pos = IxEntrySize(slot, size, (*(int far *)(slot + 12)) - 1);
        temp = 8;
    } else {
        pos = IxEntrySize(slot, size + 1, (*(int far *)(slot + 12)) - 1);
        temp = 12;
    }
    if (value <= pos) {
        if ((IxKeySize(index, page, slot, size - 1)) == 1) {
            value += temp;
        } else {
            value += temp + (*(int far *)(page + 4));
        }
        if (((unsigned)((*(unsigned int far *)(*(char far * far *)(index +
            4))) - 16u)) > ((unsigned)value)) {
            IxSplitRight(index, page, key, slot, size, offset, record);
            return;
        }
    }
    IxSplitLeft(index, page, key, slot, size, offset, record);
}
