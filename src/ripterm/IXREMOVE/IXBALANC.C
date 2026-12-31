/* Balance the child pages on either side of a deletion. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxRebalance();
extern int far IxChild();
extern long far CacheRead();
extern int far CacheRelease();

/* Handle balance in the index tree. Uses CacheRead and CacheRelease. */
int far IxBalance(char far *index, long number, int slot)
{
    int status;  /* Result from IxRebalance */
    char far *page;  /* Result from CacheRead */
    long left;  /* Left */
    long right;  /* Right */
    long child;  /* Child page reference */
    int result;  /* Result from IxRebalance */
    volatile long cache;  /* Passed to CacheRead */

    cache = (*(long far *)((*(char far **)(index + 4)) + 32));
    if (number) {
        if (!(page = (char far *)CacheRead(cache, number))) {
            IxError = 6;
        failed:
            IxErrorSite = 46;
            return -1;
        }
        status = 1;
        if (slot > -1) {
            if (slot > 0) {
                left = (*(long far *)(page + ((slot - 1) * 12) + 24));
            } else {
                left = (*(long far *)page);
            }
            right = (*(long far *)(page + (slot * 12) + 24));
            if ((IxChild(index, right, (char far *)&child)) == -1) {
                goto release;
            }
            if (!child) {
                goto tryRight;
            }
            if ((status = IxRebalance(index, left, right)) == -1) {
                goto release;
            }
            if (status != 1) {
                goto tryRight;
            }
            if ((CacheRelease(cache, page)) == -1) {
                IxError = 9;
                goto failed;
            }
            return 1;
        } else {
            left = (*(long far *)page);
        tryRight:
            result = 1;
            if (((*(int far *)(page + 12)) - 1) > slot) {
                right = (*(long far *)(page + ((slot + 1) * 12) + 24));
                if ((IxChild(index, left, (char far *)&child)) == -1 ||
                    (child &&
                     (result = IxRebalance(index, left, right)) == -1)) {
                release:
                    CacheRelease(cache, page);
                    return -1;
                }
            }
            if ((CacheRelease(cache, page)) != -1) {
                goto checkMerge;
            }
        }
        IxError = 9;
        goto failed;
    checkMerge:
        if (status == 3 || result == 3) {
            return 3;
        }
    }
    return 1;
}
