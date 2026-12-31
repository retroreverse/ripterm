/* Index move right. */

extern int far IxLeafRight();
extern int far IxBranchRight();

/* Move index right. Calls IxLeafRight and IxBranchRight. */
void far IxMoveRight(long index, long page, char far *key, int slot, long size)
{
    if ((*(long far *)key) == (-1L)) {
        IxLeafRight(index, page, (int)(*(long *)&key), (*(int *)((char *)&key
            + 2)), slot, size);
    } else {
        IxBranchRight(index, page, key, slot, size);
    }
}
