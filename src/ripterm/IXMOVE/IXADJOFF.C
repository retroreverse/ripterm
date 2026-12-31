/* Index adjust offsets. */

/* Handle adjust offsets in the index tree. Called by IxMoveData. */
void far IxAdjustOffsets(char far *index, char far *page, int key)
{
    int value, j, k;
    int temp;

    value = (*(int far *)(page + 14));
    if ((*(long far *)index) == (-1L)) {
        j = 0;
        while (j < key) {
            if ((*(int far *)(page + (j << 3) + 16)) != (*(int far *)(page +
                ((j + 1) << 3) + 16))) {
                temp = (*(int far *)(page + (j << 3) + 18));
            } else {
                temp = 0;
            }
            (*(int far *)(page + (j << 3) + 16)) = value;
            value += temp;
            j++;
        }
        (*(int far *)(page + 12)) += key;
    } else {
        k = key;
        k--;
        j = 0;
        while (j < k) {
            if ((*(int far *)(page + (j * 12) + 16)) != (*(int far *)(page +
                ((j + 1) * 12) + 16))) {
                temp = (*(int far *)(page + (j * 12) + 18));
            } else {
                temp = 0;
            }
            (*(int far *)(page + (j * 12) + 16)) = value;
            value += temp;
            j++;
        }
        if ((*(int far *)(page + 12)) == (-1)) {
            (*(int far *)(page + 12)) = k;
        } else {
            (*(int far *)(page + 12)) += k;
        }
    }
}
