/* Index append data. */

extern int far memmove();
extern int far IxKeyOffset();

/* Append index data. Calls IxKeyOffset. */
void far IxAppendData(long index, char far *page, char far *key, int slot)
{
    int i;
    int temp;
    long offset;  /* Displacement */
    long offset2;  /* Passed to memmove */

    temp = (*(int far *)(page + 12)) - 1;
    if ((*(long far *)key) == (-1L)) {
        offset = (long)(key + (*(int far *)(key + 16)));
        i = ((*(int far *)(key + ((slot - 1) << 3) + 16)) - (*(int far *)(key
            + 16))) + (*(int far *)(key + ((slot - 1) << 3) + 18));
        if ((IxKeyOffset(index, page, temp, key, 0)) == 1) {
            (*(int *)(char *)&offset) += (*(int far *)(key + 18));
            i -= (*(int far *)(key + 18));
        }
        offset2 = (long)(page + (*(int far *)(page + (temp << 3) + 16)) +
            (*(int far *)(page + (temp << 3) + 18)));
    } else {
        offset = (long)(key + (*(int far *)(key + 16)));
        if (slot > 1) {
            i = ((*(int far *)(key + ((slot - 2) * 12) + 16)) - (*(int far
                *)(key + 16))) + (*(int far *)(key + ((slot - 2) * 12) + 18));
        } else {
            i = 0;
        }
        if ((IxKeyOffset(index, page, temp, key, 0)) == 1) {
            (*(int *)(char *)&offset) += (*(int far *)(key + 18));
            i -= (*(int far *)(key + 18));
        }
        offset2 = (long)(page + (*(int far *)(page + (temp * 12) + 16)) +
            (*(int far *)(page + (temp * 12) + 18)));
        if ((*(int far *)(key + 12)) > (slot - 1)) {
            (*(long far *)key) = (*(long far *)(key + ((slot - 1) * 12) + 24));
        }
    }
    (*(int far *)(page + 14)) = (*(int far *)(page + 16));
    memmove(offset2, offset, i);
}
