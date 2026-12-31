/* Compute the space occupied by the keys on a page. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxEntrySize();
extern long far CacheRead();
extern int far CacheRelease();

/* Handle room in the index tree. Uses CacheRead and CacheRelease. */
int far IxRoom(char far *index, long number)
{
    int count;  /* Result from IxEntrySize */
    char far *page;  /* Result from CacheRead */
    long cache;  /* Passed to CacheRead */

    cache = (*(long far *)((*(char far **)(index + 4)) + 32));
    if (!(page = (char far *)CacheRead(cache, number))) {
        IxError = 6;
    failed:
        IxErrorSite = 45;
        return -1;
    }
    if ((*(int far *)(page + 12)) > 0) {
        count = IxEntrySize(page, 0, (*(int far *)(page + 12)) - 1);
    } else {
        count = 0;
    }
    if ((CacheRelease(cache, page)) == -1) {
        IxError = 9;
        goto failed;
    }
    return count;
}
