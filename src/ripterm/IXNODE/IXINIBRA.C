/* Index init branch. */

/* Initialize index branch. Called by IxNewRoot and IxSplitPage. */
void far IxInitBranch(char far *page, long left, long right, long child, int
    level)
{
    (*(long far *)page) = left;
    (*(long far *)(page + 4)) = right;
    (*(long far *)(page + 8)) = child;
    (*(int far *)(page + 12)) = -1;
    (*(int far *)(page + 14)) = level;
}
