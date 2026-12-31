/* Advance index cursor. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxHead();
extern long far CacheRead();
extern int far CacheRelease();

/* Handle step in the index tree. Uses IxHead and CacheRelease. */
int far IxStep(char far *index)
{
    char far *page;  /* Result from CacheRead */
    long cache;  /* Passed to CacheRead */

    cache = (*(long far *)((*(char far * far *)(index + 4)) + 32));
    if ((*(int far *)(index + 12)) == (-3)) {
        return -3;
    }
    if ((*(int far *)(index + 12)) == (-2)) {
        return IxHead(index);
    }
    if (!(page = (char far *)CacheRead(cache, (*(long far *)(index + 14))))) {
        IxError = 6;
        IxErrorSite = 16;
        return -1;
    }
    if ((*(int far *)(index + 18)) == ((*(int far *)(page + 12)) - 1)) {
        (*(long far *)(index + 14)) = (*(long far *)(page + 8));
        (*(int far *)(index + 18)) = 0;
    } else {
        (*(int far *)(index + 18))++;
    }
    CacheRelease(cache, page);
    if (!(*(long far *)(index + 14))) {
        (*(int far *)(index + 12)) = -3;
        (*(long far *)(index + 14)) = -1L;
        (*(int far *)(index + 18)) = -1;
        return -3;
    }
    return 1;
}
