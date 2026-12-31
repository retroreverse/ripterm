/* Index find slot. */

extern int far IxScanPage();

/* Find index slot. Calls IxScanPage. */
void far IxFindSlot(long index, char far *page, long key, long slot)
{
    IxScanPage(index, (*(long far *)page), (*(long far *)(page + 4)), (*(int
        far *)(page + 8)), key, slot);
}
