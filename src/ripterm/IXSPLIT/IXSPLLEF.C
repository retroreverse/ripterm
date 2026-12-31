/* Find a split point and move the left group of keys. */

extern int far abs();
extern int far IxInsertPage();
extern int far IxSplitPage();
extern int far IxLeftSize();
extern int far IxMoveKeys();
extern int far IxEntrySize();
extern int far IxKeySize();

/* Find a split point and move the left group of keys. Uses IxEntrySize and IxInsertPage. */
int far IxSplitLeft(char far *index, char far *key, long number,
                    char far *page, int slot, long parent, int parentSlot)
{
    register int right;  /* Result from IxEntrySize */
    int extra;  /* Result from IxLeftSize */
    int left;  /* Result from IxEntrySize */
    int split;  /* Split */
    int limit;  /* Upper bound */

    limit = (*(unsigned int far *)(*(char far **)(index + 4))) - 16u;
    split = slot;
    left = IxEntrySize(page, 0, split - 1);
    right = IxEntrySize(page, slot, (*(int far *)(page + 12)) - 1);
    if ((*(long far *)page) == -1L) {
        if ((*(int far *)(page + 12)) > slot &&
            (IxKeySize(index, key, page, slot)) == 1) {
            extra = 8;
        } else {
            extra = (*(int far *)(key + 4));
            extra += 8;
        }
    } else {
        extra = 0;
    }
    right += extra;
    while (left > right && split > 1) {
        extra = IxLeftSize(index, key, page, slot, split);
        if ((right + extra) >= limit ||
            (abs(left - right)) <= (abs(left - (right + extra)))) {
            break;
        }
        split--;
        right += extra;
        left = IxEntrySize(page, 0, split - 1);
    }
    if ((IxSplitPage(index, number, page)) == -1) {
        return -1;
    }
    if ((IxMoveKeys(index, number, (*(int far *)(page + 12)) - split)) == -1 ||
        (IxInsertPage(index, key, (*(long far *)(page + 8)), parent,
                      parentSlot)) == -1) {
        return -1;
    }
    return 2;
}
