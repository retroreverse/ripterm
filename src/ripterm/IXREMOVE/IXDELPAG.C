/* Remove a page from the index. */

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxDropKey();
extern int far IxBalance();
extern int far IxReleasePage();
extern int far IxUsed();
extern int far IxFindSlot();
extern long far CacheRead();
extern int far CacheWrite();
extern int far CacheRelease();

/* Remove a page from the index. Uses CacheRead and CacheWrite. */
int far IxDeletePage(char far *index, long key, long pageNo, long parent,
                     int parentSlot)
{
    int status;  /* Value returned to the caller */
    char far *page;  /* Result from CacheRead */
    int balance;  /* Result from IxBalance */
    int slot;  /* Slot number */
    long cache;  /* Passed to CacheRead */

    cache = (*(long far *)((*(char far **)(index + 4)) + 32));
    if (!(page = (char far *)CacheRead(cache, pageNo))) {
        IxError = 6;
    failed:
        IxErrorSite = 27;
        return -1;
    }
    if (IxFindSlot(index, key, page, (char far *)&slot)) {
        CacheRelease(cache, page);
        IxError = 21;
        goto failed;
    }
    if (((*(long far *)page) == -1L && (*(int far *)(page + 12)) > 1) ||
        ((*(long far *)page) != -1L && (*(int far *)(page + 12)) > 0)) {
        IxDropKey(index, pageNo, page, slot);
        status = 1;
    } else {
        IxDropKey(index, pageNo, page, slot);
        if ((IxReleasePage(index, pageNo, page)) == -1) {
            CacheRelease(cache, page);
            return -1;
        }
        status = 3;
    }
    if ((*(long far *)page) &&
        ((unsigned)(IxUsed(index, page))) <
            (((unsigned)(((*(unsigned int far *)(*(char far **)(index + 4))) -
                          16u) *
                         3)) >>
             2)) {
        if ((balance = IxBalance(index, parent, parentSlot)) == -1) {
            status = -1;
        }
        if (balance == 3) {
            status = 3;
        }
    }
    if ((CacheWrite(cache, page, 0)) == -1 && status != -1) {
        IxError = 8;
        goto failed;
    }
    return status;
}
