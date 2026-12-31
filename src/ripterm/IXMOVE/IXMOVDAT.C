/* Index move data. */

extern int far IxCopyData();
extern int far IxAdjustOffsets();

void far IxMoveData(long index, long page, long key, int slot)
{
    IxCopyData(index, page, key, slot);
    IxAdjustOffsets(page, key, slot);
}
