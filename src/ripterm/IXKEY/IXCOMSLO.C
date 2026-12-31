/* Index compare slot. */

extern int IxError;
extern int IxErrorSite;
extern int far IxParent();
extern long far CacheRead();
extern int far CacheRelease();

int far IxCompareRecord() { }

int far IxCompareSlot(char far *index, char far *page, char far *key, char
    far *slot)
{
    long offset;
    char far *pagePtr;
    long offset2;

    offset2 = (*(long far *)((*(char far * far *)(index + 4)) + 32));
    if ((*(int far *)(key + 12)) == (-1)) {
        (*(int far *)slot) = -1;
    } else {
        if ((IxParent(index, (*(long far *)key), (char far *)&offset)) ==
            (-1)) {
            return -1;
        }
        if (!(pagePtr = (char far *)CacheRead(offset2, offset))) {
            IxError = 6;
        resume:;
            IxErrorSite = 31;
            return -1;
        }
        (*(int far *)slot) = IxCompareRecord(index, (*(long far *)page),
            (*(long far *)(page + 4)), (*(int far *)(page + 8)), pagePtr +
            (*(int far *)(pagePtr + 16)), (*(long far *)(pagePtr + 18)),
            (*(int far *)(pagePtr + 22)));
        if ((CacheRelease(offset2, pagePtr)) == (-1)) {
            IxError = 9;
            goto resume;
        }
    }
    return 1;
}
