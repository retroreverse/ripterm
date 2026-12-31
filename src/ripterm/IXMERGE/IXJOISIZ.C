/* Allow for shared keys when joining two pages. */

extern int IxError;
extern int IxErrorSite;
extern int far IxKeyOffset();
extern int far IxParent();
extern long far CacheRead();
extern int far CacheRelease();

int far IxJoinSize(char far *index, long number, long next, char far *change)
{
    int left, right;
    char far *page;
    char far *other;
    long parentNo;
    char far *parent;
    long cache;

    cache = (*(long far *)((*(char far **)(index + 4)) + 32));
    if (!(page = (char far *)CacheRead(cache, number))) {
    readError:
        IxError = 6;
    failed:
        IxErrorSite = 45;
        return -1;
    }
    if (!(other = (char far *)CacheRead(cache, next))) {
    dropPage:
        CacheRelease(cache, page);
        goto readError;
    }
    if ((*(long far *)page) == -1L) {
        if (!(*(int far *)(page + 12)) || !(*(int far *)(other + 12))) {
            (*(int far *)change) = 0;
        } else {
            if ((IxKeyOffset(index, page, (*(int far *)(page + 12)) - 1, other,
                             0)) == 1) {
                (*(int far *)change) = -(*(int far *)(other + 18));
                goto release;
            }
            (*(int far *)change) = 0;
        }
    } else {
        if ((IxParent(index, (*(long far *)other), (char far *)&parentNo)) ==
            -1) {
            CacheRelease(cache, other);
            CacheRelease(cache, page);
            return -1;
        }
        if (!(parent = (char far *)CacheRead(cache, parentNo))) {
            CacheRelease(cache, other);
            goto dropPage;
        }
        if ((*(int far *)(page + 12)) > 0) {
            left = IxKeyOffset(index, page, (*(int far *)(page + 12)) - 1,
                               parent, 0);
        } else {
            left = 0;
        }
        if ((*(int far *)(other + 12)) > 0) {
            right = IxKeyOffset(index, other, 0, parent, 0);
        } else {
            right = 0;
        }
        (*(int far *)change) = 12;
        if (left == 1 && right == 1) {
            (*(int far *)change) -= (*(int far *)(parent + 18));
        }
        if (!left && !right) {
            (*(int far *)change) += (*(int far *)(parent + 18));
        }
        if ((CacheRelease(cache, parent)) == -1) {
            CacheRelease(cache, other);
        dropLeft:
            CacheRelease(cache, page);
            goto releaseError;
        }
    }
release:
    if ((CacheRelease(cache, other)) == -1) {
        goto dropLeft;
    }
    if ((CacheRelease(cache, page)) == -1) {
    releaseError:
        IxError = 9;
        goto failed;
    }
    return 1;
}
