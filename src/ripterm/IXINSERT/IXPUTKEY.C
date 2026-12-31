/* Index put key. */

extern long IxHandles;  /* Index handles shared across routines */
extern int far IxMakeSlot();

/* Put index key. Calls IxMakeSlot. */
int far IxPutKey(char far *index, long page, long key, char far *slot, int
    size)
{
    char far *pagePtr;  /* Address of the index page */

    if ((IxMakeSlot(index, page, slot, size)) == (-1)) {
        return -1;
    }
    if ((*(long far *)slot) == (-1L)) {
        pagePtr = (*(char far * *)&IxHandles);
        for (; pagePtr; pagePtr = (*(char far * far *)pagePtr)) {
            if ((*(long far *)(pagePtr + 4)) == (*(long far *)(index + 4))) {
                if ((*(long far *)(pagePtr + 14)) == key && (*(int far
                    *)(pagePtr + 18)) >= size) {
                    (*(int far *)(pagePtr + 18))++;
                }
                if ((*(long far *)(pagePtr + 22)) == key && (*(int far
                    *)(pagePtr + 26)) >= size) {
                    (*(int far *)(pagePtr + 26))++;
                }
            }
        }
    }
    return 1;
}
