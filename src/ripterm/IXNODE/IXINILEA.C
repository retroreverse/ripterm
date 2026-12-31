/* Index init leaf. */

/* Initialize index leaf. Called by IxFirstKey and IxSplitPage. */
void far IxInitLeaf(char far *page, long left, long right, int level)
{
    (*(long far *)page) = -1L;
    (*(long far *)(page + 4)) = left;
    (*(long far *)(page + 8)) = right;
    (*(int far *)(page + 12)) = 0;
    (*(int far *)(page + 14)) = level;
}
