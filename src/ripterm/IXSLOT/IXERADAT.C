/* Close the hole in the key data and adjust preceding slots. */

extern int far memmove();
extern int far memset();

/* Close the hole in the key data and adjust preceding slots. Called by IxEraseSlot. */
void far IxEraseData(char far *page, int slot, int offset, int size)
{
    int i;
    char far *start;  /* Passed to memset */
    long dest;  /* Passed to memmove */
    int length;  /* Data length */

    if ((*(long far *)page) == -1L || (*(int far *)(page + 12)) != -1) {
        dest = (long)((start = page + (*(int far *)(page + 14))) + size);
        length = offset - (*(int far *)(page + 14));
        memmove(dest, start, length);
        memset(start, 0, size);
        (*(int far *)(page + 14)) += size;
        if ((*(long far *)page) == -1L) {
            i = 0;
            if (i < slot) {
                do {
                    (*(int far *)(page + (i << 3) + 16)) += size;
                    i++;
                } while (i < slot);
            }
        } else {
            i = 0;
            while (i < slot) {
                (*(int far *)(page + (i * 12) + 16)) += size;
                i++;
            }
        }
    }
}
