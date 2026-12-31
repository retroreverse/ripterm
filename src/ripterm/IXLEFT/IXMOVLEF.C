/* Index move left. */

extern int far IxLeafLeft();
extern int far IxBranchLeft();

/* Move index left. Calls IxLeafLeft and IxBranchLeft. */
void far IxMoveLeft(long index, long page, char far *key, int slot, long size)
{
    if ((*(long far *)key) == (-1L)) {
        IxLeafLeft(index, page, (int)(*(long *)&key), (*(int *)((char *)&key
            + 2)), slot, size);
    } else {
        IxBranchLeft(index, page, key, slot, size);
    }
}
