/* Remove a slot and release any unshared key data. */

extern int far IxCloseGap();
extern int far IxEraseKey();
extern int far IxEraseData();

/* Remove a slot and release any unshared key data. Uses IxCloseGap and IxEraseData. */
void far IxEraseSlot(char far *page, int slot)
{
    int offset;  /* Displacement */
    int length;  /* Data length */

    if ((*(long far *)page) != -1L && slot == -1) {
        if (!(*(int far *)(page + 12))) {
            (*(int far *)(page + 12)) = -1;
            return;
        }
        (*(long far *)page) = (*(long far *)(page + 24));
        slot = 0;
    }
    if ((*(int far *)(page + 12)) < 1)
        return;
    if ((*(int far *)(page + 12)) <= slot)
        return;
    if ((IxCloseGap(page, slot)) == 1) {
        IxEraseKey(page, slot, (char far *)&offset, (char far *)&length);
    } else {
        IxEraseKey(page, slot, (char far *)&offset, (char far *)&length);
        IxEraseData(page, slot, offset, length);
    }
}
