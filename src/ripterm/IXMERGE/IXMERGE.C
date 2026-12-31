/* Merge a page with its neighbor. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxReleasePage();
extern int far IxJoinPages();
extern long far CacheRead();
extern int far CacheWrite();
extern int far CacheRelease();

/* Merge a page with its neighbor. Uses CacheRead and CacheWrite. */
int far IxMerge(char far *index, long number)
{
    int count;  /* Element count */
    char far *page;  /* Result from CacheRead */
    long cache;  /* Passed to CacheRead */

    cache = (*(long far *)((*(char far **)(index + 4)) + 32));
    if (!(page = (char far *)CacheRead(cache, number))) {
        IxError = 6;
    failed:
        IxErrorSite = 47;
        return -1;
    }
    count = (*(int far *)(page + 12));
    if ((*(long far *)page) != -1L) {
        count++;
    }
    if ((IxJoinPages(index, number, count)) == -1 ||
        (IxReleasePage(index, number, page)) == -1) {
        CacheRelease(cache, page);
        return -1;
    }
    if ((CacheWrite(cache, page, 0)) == -1) {
        IxError = 8;
        goto failed;
    }
    return 1;
}
