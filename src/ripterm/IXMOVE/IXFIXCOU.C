/* Index fix counts. */

extern long IxHandles;  /* Index handles shared across routines */

/* Handle fix counts in the index tree. Called by IxMoveKeys. */
void far IxFixCounts(char far *index, long page, char far *key)
{
    int value;
    long offset;  /* Displacement */
    long offset2;  /* Offset 2 */
    char far *pagePtr;  /* Address of the index page */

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
