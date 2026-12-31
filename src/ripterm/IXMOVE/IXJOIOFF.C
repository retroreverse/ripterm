/* Index join offsets. */

extern int far IxKeyOffset();

/* Join index offsets. Calls IxKeyOffset. */
void far IxJoinOffsets(long index, char far *page, char far *key, int slot)
{
    int value, j;
    int temp;
    int temp2;
    int temp3;

    value = (*(int far *)(page + 12));
    if ((*(long far *)key) == (-1L)) {
        temp2 = (*(int far *)(page + ((value - 1) << 3) + 16));
        if (!(IxKeyOffset(index, page, value - 1, key, 0))) {
            temp2 += (*(int far *)(page + ((value - 1) << 3) + 18));
        }
        j = 0;
        while (j < slot) {
            if ((*(int far *)(page + ((value + j) << 3) + 16)) != (*(int far
                *)(page + (((value + j) + 1) << 3) + 16))) {
                temp3 = (*(int far *)(page + ((value + j) << 3) + 18));
            } else {
                temp3 = 0;
            }
            (*(int far *)(page + ((value + j) << 3) + 16)) = temp2;
            temp2 += temp3;
            j++;
        }
        (*(int far *)(page + 12)) += slot;
        return;
    }
    temp = slot - 1;
    temp2 = (*(int far *)(page + ((value - 1) * 12) + 16));
    if (!(IxKeyOffset(index, page, value - 1, key, 0))) {
        temp2 += (*(int far *)(page + ((value - 1) * 12) + 18));
    }
    j = 0;
    while (j < temp) {
        if ((*(int far *)(page + ((value + j) * 12) + 16)) != (*(int far
            *)(page + (((value + j) + 1) * 12) + 16))) {
            temp3 = (*(int far *)(page + ((value + j) * 12) + 18));
        } else {
            temp3 = 0;
        }
        (*(int far *)(page + ((value + j) * 12) + 16)) = temp2;
        temp2 += temp3;
        j++;
    }
    (*(int far *)(page + 12)) += temp;
}
