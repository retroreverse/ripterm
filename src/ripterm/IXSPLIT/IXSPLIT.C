/* Try both neighbors before dividing the index page. */

extern int far IxPutKey();
extern int far IxParentKey();
extern int far IxDivide();
extern int far IxTryLeft();
extern int far IxTryRight();
extern int far IxFindSlot();

/* Handle split in the index tree. Uses IxTryRight and IxDivide. */
int far IxSplit(long index, long key, long number, long page, int slot,
                long parent, register int parentSlot)
{
    int right;  /* Result from IxTryRight */
    int left;  /* Result from IxTryLeft */
    int split;  /* Result from IxParentKey */

    if ((right = IxTryRight(index, key, page, slot, parent, parentSlot)) ==
        -1) {
        return -1;
    }
    if (right != 5) {
        if ((left = IxTryLeft(index, key, page, slot, parent, parentSlot)) ==
            -1) {
            return -1;
        }
        if (left != 5) {
            goto locate;
        }
    }
    return 5;
locate:
    IxFindSlot(index, key, page, (char far *)&slot);
    if ((split = IxParentKey(index, key, page, slot)) == -1) {
        return -1;
    }
    if (!split) {
        if ((IxPutKey(index, key, number, page, slot)) == -1) {
            return -1;
        }
        if (right == 4 || left == 4) {
            return 4;
        }
        return 1;
    }
    return IxDivide(index, key, number, page, slot, parent, parentSlot);
}
