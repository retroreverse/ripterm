/* Index join counts. */

extern long IxHandles;  /* Index handles shared across routines */

/* Join index counts. Called by IxJoinPages. */
void far IxJoinCounts(char far *index, char far *page, long key, char far
    *slot, int size)
{
    int value;
    long offset;  /* Displacement */
    long offset2;  /* Offset 2 */
    char far *pagePtr;  /* Address of the index page */

    offset2 = (*(long far *)(index + 4));
    offset = (*(long far *)(slot + 4));
    value = (*(int far *)(page + 12));
    value -= size;
    pagePtr = (*(char far * *)&IxHandles);
    for (; pagePtr; pagePtr = (*(char far * far *)pagePtr)) {
        if ((*(long far *)(pagePtr + 4)) == offset2) {
            if ((*(long far *)(pagePtr + 14)) == key) {
                if ((*(int far *)(pagePtr + 18)) >= size) {
                    (*(int far *)(pagePtr + 18)) -= size;
                } else {
                    (*(long far *)(pagePtr + 14)) = offset;
                    (*(int far *)(pagePtr + 18)) += value;
                }
            }
            if ((*(long far *)(pagePtr + 22)) == key) {
                if ((*(int far *)(pagePtr + 26)) >= size) {
                    (*(int far *)(pagePtr + 26)) -= size;
                } else {
                    (*(long far *)(pagePtr + 22)) = offset;
                    (*(int far *)(pagePtr + 26)) += value;
                }
            }
        }
    }
}
