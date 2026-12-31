/* Index split right. */

extern int far abs();
extern int far IxInsertPage();
extern int far IxSplitPage();
extern int far IxRightSize();
extern int far IxMoveKeys();
extern int far IxEntrySize();
extern int far IxKeySize();

/* Split index right. Uses IxEntrySize and IxInsertPage. */
int far IxSplitRight(char far *index, char far *page, long key, char far
    *slot, int size, long offset, int record)
{
    int value;  /* Result from IxEntrySize */
    int temp;
    int temp2;
    int temp3;
    int temp4;

    temp4 = (*(unsigned int far *)(*(char far * far *)(index + 4))) - 16u;
    temp2 = size;
    value = IxEntrySize(slot, 0, size - 1);
    if ((*(long far *)slot) == (-1L)) {
        temp = IxEntrySize(slot, size, (*(int far *)(slot + 12)) - 1);
    } else {
        temp = IxEntrySize(slot, size + 1, (*(int far *)(slot + 12)) - 1);
    }
    if (size > 0 && (IxKeySize(index, page, slot, size - 1)) == 1) {
        temp3 = 8;
    } else {
        temp3 = (*(int far *)(page + 4)) + 8;
    }
    value += temp3;
    while (value < temp && (*(int far *)(slot + 12)) > temp2) {
        temp3 = IxRightSize(index, page, slot, size, temp2);
        if ((value + temp3) >= temp4 || (abs(temp - value)) <= (abs(temp -
            (value + temp3)))) {
            break;
        }
        temp2++;
        value += temp3;
        if ((*(long far *)slot) == (-1L)) {
            temp = IxEntrySize(slot, temp2, (*(int far *)(slot + 12)) - 1);
        } else {
            temp = IxEntrySize(slot, temp2 + 1, (*(int far *)(slot + 12)) - 1);
        }
    }
    if ((IxSplitPage(index, key, slot)) == (-1)) {
        return -1;
    }
    if ((IxMoveKeys(index, key, (*(int far *)(slot + 12)) - temp2)) == (-1)
        || (IxInsertPage(index, page, key, offset, record)) == (-1)) {
        return -1;
    }
    return 2;
}
