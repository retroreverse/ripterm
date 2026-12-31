/* Index drop key. */

extern long IxHandles;  /* Index handles shared across routines */
extern int far IxEraseSlot();

/* Drop index key. Calls IxEraseSlot. */
void far IxDropKey(char far *index, long page, char far *key, int slot)
{
    char far *pagePtr;  /* Address of the index page */

    IxEraseSlot(key, slot);
    if ((*(long far *)key) == (-1L)) {
        pagePtr = (*(char far * *)&IxHandles);
        for (; pagePtr; pagePtr = (*(char far * far *)pagePtr)) {
            if ((*(long far *)(pagePtr + 4)) == (*(long far *)(index + 4))) {
                if ((*(long far *)(pagePtr + 14)) == page) {
                    if ((*(int far *)(pagePtr + 18)) == (*(int far *)(key +
                        12)) && (*(int far *)(pagePtr + 18)) == slot) {
                        if (!(*(long far *)(key + 8))) {
                            (*(int far *)(pagePtr + 12)) = -3;
                            (*(long far *)(pagePtr + 14)) = -1L;
                            (*(int far *)(pagePtr + 18)) = -1;
                        } else {
                            (*(long far *)(pagePtr + 14)) = (*(long far
                                *)(key + 8));
                            (*(int far *)(pagePtr + 18)) = 0;
                        }
                    } else {
                        if ((*(int far *)(pagePtr + 18)) > slot) {
                            (*(int far *)(pagePtr + 18))--;
                        }
                    }
                }
                if ((*(long far *)(pagePtr + 22)) == page) {
                    if ((*(int far *)(pagePtr + 26)) == (*(int far *)(key +
                        12)) && (*(int far *)(pagePtr + 26)) == slot) {
                        if (!(*(long far *)(key + 8))) {
                            (*(int far *)(pagePtr + 20)) = -3;
                            (*(long far *)(pagePtr + 22)) = -1L;
                            (*(int far *)(pagePtr + 26)) = -1;
                        } else {
                            (*(long far *)(pagePtr + 22)) = (*(long far
                                *)(key + 8));
                            (*(int far *)(pagePtr + 26)) = 0;
                        }
                    } else {
                        if ((*(int far *)(pagePtr + 26)) > slot) {
                            (*(int far *)(pagePtr + 26))--;
                        }
                    }
                }
            }
        }
    }
}
