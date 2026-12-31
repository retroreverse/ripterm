/* Index child page. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern long far CacheRead();
extern int far CacheRelease();

/* Handle child page in the index tree. Calls CacheRead and CacheRelease. */
int far IxChildPage(char far *index, char far *page, int key, char far *slot,
    char far *size)
{
    char far *pagePtr;  /* Result from CacheRead */
    long offset;  /* Passed to CacheRead */

    offset = (*(long far *)((*(char far * far *)(index + 4)) + 32));
    (*(int far *)slot) = key - 1;
    if ((*(int far *)slot) < (-1)) {
        (*(int far *)slot) = -1;
    }
    if ((*(int far *)slot) == (-1)) {
        (*(long far *)size) = (*(long far *)page);
    } else {
        (*(long far *)size) = (*(long far *)(page + ((*(int far *)slot) * 12)
            + 24));
    }
    if (!(pagePtr = (char far *)CacheRead(offset, (*(long far *)size)))) {
    resume:;
        IxError = 6;
    resume2:;
        IxErrorSite = 42;
        return -1;
    }
    (*(long far *)size) = (*(long far *)(pagePtr + 8));
    (*(int far *)slot)++;
    if ((*(int far *)(page + 12)) > (*(int far *)slot) && (*(long far *)size)
        == (*(long far *)(page + ((*(int far *)slot) * 12) + 24))) {
        if ((CacheRelease(offset, pagePtr)) == (-1)) {
            goto resume3;
        }
        if (!(pagePtr = (char far *)CacheRead(offset, (*(long far *)size)))) {
            goto resume;
        }
        (*(long far *)size) = (*(long far *)(pagePtr + 8));
        (*(int far *)slot)++;
    }
    if ((CacheRelease(offset, pagePtr)) == (-1)) {
    resume3:;
        IxError = 9;
        goto resume2;
    }
    return 1;
}
