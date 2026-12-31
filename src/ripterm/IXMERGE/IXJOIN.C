/* Index join. */

extern int far IxRoom();
extern int far IxJoinSize();

/* Join index. Calls IxRoom and IxJoinSize. */
int far IxJoin(long index, long page, long key)
{
    int temp;
    int temp2;
    int temp3;

    if ((temp = IxRoom(index, page)) == (-1)) {
        return -1;
    }
    if ((temp2 = IxRoom(index, key)) == (-1) || (IxJoinSize(index, page, key,
        (char far *)&temp3)) == (-1)) {
        return -1;
    }
    return ((temp + temp2) + temp3) + 16;
}
