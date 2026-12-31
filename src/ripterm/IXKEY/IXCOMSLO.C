/* Index compare slot. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxParent();
extern long far CacheRead();
extern int far CacheRelease();

/* Local call target for BCC. The object joiner resolves IxCompareRecord in its own
   module. */
int far IxCompareRecord() { }

/* Compare index slot. Uses IxParent and CacheRelease. */
int far IxCompareSlot(char far *index, char far *page, char far *key, char
    far *slot)
{
    long offset;  /* Displacement */
    char far *pagePtr;  /* Result from CacheRead */
    long offset2;  /* Passed to CacheRead */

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
