/* Merge a page with its neighbor. */

extern int IxError;
extern int IxErrorSite;
extern int far IxReleasePage();
extern int far IxJoinPages();
extern long far CacheRead();
extern int far CacheWrite();
extern int far CacheRelease();

int far IxMerge(char far *index, long number)
{
    int count;
    char far *page;
    long cache;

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
