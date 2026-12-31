/* Index erase key. */

extern int far memmove();
extern int far memset();

/* Erase index key. Calls memmove and memset. */
void far IxEraseKey(char far *index, int page, char far *key, char far *slot)
{
    int value;
    long offset;  /* Displacement */
    char far *pagePtr;  /* Passed to memmove */
    long offset2;  /* Passed to memset */

    if ((*(long far *)index) == (-1L)) {
        (*(int far *)key) = (*(int far *)(index + (page << 3) + 16));
        (*(int far *)slot) = (*(int far *)(index + (page << 3) + 18));
        value = 8;
        pagePtr = index + (page << 3) + 16;
        offset = (long)(pagePtr + value);
        page = (((*(int far *)(index + 12)) - page) - 1) * value;
        offset2 = (long)(index + (((*(int far *)(index + 12)) - 1) << 3) + 16);
    } else {
        (*(int far *)key) = (*(int far *)(index + (page * 12) + 16));
        (*(int far *)slot) = (*(int far *)(index + (page * 12) + 18));
        value = 12;
        pagePtr = index + (page * 12) + 16;
        offset = (long)(pagePtr + value);
        page = (((*(int far *)(index + 12)) - page) - 1) * value;
        offset2 = (long)(index + (((*(int far *)(index + 12)) - 1) * 12) + 16);
    }
    memmove(pagePtr, offset, page);
    memset(offset2, 0, value);
    (*(int far *)(index + 12))--;
}
