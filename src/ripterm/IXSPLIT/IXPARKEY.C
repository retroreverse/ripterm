/* Check whether the parent key will fit. */

typedef struct {
    char far *data;  /* Payload */
    int size;  /* Storage size */
    long record;  /* Record reference */
    int flags;  /* Option bits */
    long child;  /* Child page reference */
} Key;

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxSpaceNeeded();
extern int far IxParent();
extern long far CacheRead();
extern int far CacheRelease();

/* Check whether the parent key will fit. Uses IxParent and CacheRelease. */
int far IxParentKey(char far *index, Key far *key, char far *page, int slot)
{
    int space;  /* Result from IxSpaceNeeded */
    long parentNo;  /* Parent no */
    char far *parent;  /* Result from CacheRead */
    long cache;  /* Passed to CacheRead */
    Key separator;  /* Separator */

    cache = (*(long far *)((*(char far **)(index + 4)) + 32));
    if ((*(long far *)page) == -1L) {
        if ((*(int far *)(page + 12))) {
            goto checkSpace;
        }
        return 0;
    }
    if ((*(int far *)(page + 12)) == -1) {
        return 0;
    }
checkSpace:
    space = (*(int far *)(page + 12));
    space--;
    if ((*(long far *)page) != -1L && slot == -1) {
        if ((IxParent(index, (*(long far *)page), (char far *)&parentNo)) !=
            -1) {
            if (!(parent = (char far *)CacheRead(cache, parentNo))) {
                IxError = 6;
            } else {
                separator.data = (parent + (*(int far *)(parent + 16)));
                separator.size = (*(int far *)(parent + 18));
                separator.record = (*(long far *)(parent + 20));
                separator.flags = key->flags;
                separator.child = (*(long far *)page);
                space = IxSpaceNeeded(index, &separator, page, 0, 0, space);
                if ((CacheRelease(cache, parent)) != -1) {
                    goto done;
                }
                IxError = 9;
            }
            IxErrorSite = 21;
        }
        return -1;
    }
    space = IxSpaceNeeded(index, key, page, slot, 0, space);
done:
    if (space == 1) {
        return 0;
    }
    return 1;
}
