/* Index left slot. */

extern int far IxChild();

int far IxLeftSlot(long index, char far *page, int key, char far *slot)
{
    long offset;
    long offset2;

    (*(int far *)slot) = key - 1;
    if ((*(int far *)slot) < (-1)) {
        (*(int far *)slot) = -1;
    }
    if ((*(int far *)slot) == (-1)) {
        offset = (*(long far *)page);
    } else {
        offset = (*(long far *)(page + ((*(int far *)slot) * 12) + 24));
    }
    if ((IxChild(index, offset, (char far *)&offset2)) == (-1)) {
        return -1;
    }
    if (offset2) {
        (*(int far *)slot)++;
        offset = (*(long far *)(page + ((*(int far *)slot) * 12) + 24));
        if ((IxChild(index, offset, (char far *)&offset2)) == (-1)) {
            return -1;
        }
        if (offset2) {
            (*(int far *)slot)++;
        }
    }
    return 1;
}
