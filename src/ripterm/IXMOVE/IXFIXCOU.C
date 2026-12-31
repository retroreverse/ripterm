/* Index fix counts. */

extern long IxHandles;

void far IxFixCounts(char far *index, long page, char far *key)
{
    int value;
    long offset;
    long offset2;
    char far *pagePtr;

    offset2 = (*(long far *)(index + 4));
    offset = (*(long far *)(key + 8));
    value = (*(int far *)(key + 12));
    pagePtr = (*(char far * *)&IxHandles);
    for (; pagePtr; pagePtr = (*(char far * far *)pagePtr)) {
        if ((*(long far *)(pagePtr + 4)) == offset2) {
            if ((*(long far *)(pagePtr + 14)) == page && (*(int far
                *)(pagePtr + 18)) >= value) {
                (*(long far *)(pagePtr + 14)) = offset;
                (*(int far *)(pagePtr + 18)) -= value;
            }
            if ((*(long far *)(pagePtr + 22)) == page && (*(int far
                *)(pagePtr + 26)) >= value) {
                (*(long far *)(pagePtr + 22)) = offset;
                (*(int far *)(pagePtr + 26)) -= value;
            }
        }
    }
}
