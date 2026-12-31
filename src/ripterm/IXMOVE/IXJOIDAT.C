/* Index join data. */

extern int far IxAppendData();
extern int far IxJoinOffsets();

/* Join index data. Calls IxAppendData and IxJoinOffsets. */
void far IxJoinData(long index, long page, long key, int slot)
{
    IxAppendData(index, page, key, slot);
    IxJoinOffsets(index, page, key, slot);
}
