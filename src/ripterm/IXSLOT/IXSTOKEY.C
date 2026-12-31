/* Make room in the data area and copy the new key. */

extern int far memmove();

/* Make room in the data area and copy the new key. Calls memmove. */
void far IxStoreKey(char far *index, char far *key, char far *page, int slot,
                    int offset)
{
    int length, i;  /* Data length */
    char far *start;  /* Starting position */
    long dest;  /* Passed to memmove */
    int size;  /* Storage size */

    size = (*(int far *)(key + 4));
    dest = (long)((start = page + (*(int far *)(page + 14))) - size);
    if ((*(int far *)(page + 12)) == (slot + 1)) {
        length = (*(int far *)(*(char far **)(index + 4)));
    } else {
        length = (*(int far *)(page +
                               ((*(long far *)page) == -1L ? (slot + 1) << 3
                                                           : (slot + 1) * 12) +
                               16));
    }
    length -= (*(int far *)(page + 14));
    memmove(dest, start, length);
    dest = (long)(page + offset);
    memmove(dest, (*(long far *)key), size);
    (*(int far *)(page + 14)) -= size;
    if ((*(long far *)page) == -1L) {
        i = 0;
        if (i < slot) {
            do {
                (*(int far *)(page + (i << 3) + 16)) -= size;
                i++;
            } while (i < slot);
        }
    } else {
        i = 0;
        while (i < slot) {
            (*(int far *)(page + (i * 12) + 16)) -= size;
            i++;
        }
    }
}
