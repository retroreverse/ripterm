/* Index right slot. */

extern int far IxChild();
extern int far IxLink();

int far IxRightSlot(long index, char far *page, int key, char far *slot)
{
    long offset;

    if (key == (-1)) {
        if (!(*(int far *)(page + 12))) {
            if ((IxChild(index, (*(long far *)(page + 8)), slot)) != (-1)) {
                return 1;
            }
            return -1;
        }
        (*(long far *)slot) = (*(long far *)(page + 24));
    } else {
        if (!key) {
            offset = (*(long far *)page);
        } else {
            offset = (*(long far *)(page + ((key - 1) * 12) + 24));
        }
        if ((IxLink(index, offset, slot)) == (-1)) {
            return -1;
        }
    }
    return 1;
}
