/* Index join links. */

extern int far memmove();
extern int far IxJoinParent();

int far IxJoinLinks(long index, char far *page, char far *key, int slot)
{
    int value, pos;
    long offset;
    long offset2;

    if ((*(long far *)key) != (-1L)) {
        if ((IxJoinParent(index, page, key)) == (-1)) {
            return -1;
        }
        slot--;
    }
    value = (*(int far *)(page + 12));
    if ((*(long far *)key) == (-1L)) {
        offset = (long)(key + 16);
        offset2 = (long)(page + (value << 3) + 16);
        pos = slot;
        pos <<= 3;
    } else {
        offset = (long)(key + 16);
        offset2 = (long)(page + (value * 12) + 16);
        pos = slot * 12;
    }
    memmove(offset2, offset, pos);
    return 1;
}
