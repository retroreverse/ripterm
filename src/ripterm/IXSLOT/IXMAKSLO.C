/* Insert a key and make space for its data if needed. */

typedef struct {
    char far *data;  /* Payload */
    int size;  /* Storage size */
    long record;  /* Record reference */
    int flags;  /* Option bits */
    long child;  /* Child page reference */
} Key;

extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxOpenGap();
extern int far IxStoreKey();
extern int far IxSlotSpace();
extern int far IxParent();
extern long far CacheRead();
extern int far CacheRelease();

/* Insert a key and make space for its data if needed. Uses IxParent and CacheRelease. */
int far IxMakeSlot(char far *index, Key far *key, char far *page, int slot)
{
    int offset;  /* Displacement */
    long parentNo;  /* Parent no */
    char far *parent;  /* Result from CacheRead */
    long child;  /* Child page reference */
    long cache;  /* Passed to CacheRead */
    Key separator;  /* Separator */

    cache = (*(long far *)((*(char far **)(index + 4)) + 32));
    parent = (char far *)0L;
    if ((*(long far *)page) != -1L && slot == -1) {
        if ((*(int far *)(page + 12)) == -1) {
            (*(long far *)page) = key->child;
            (*(int far *)(page + 12)) = 0;
            return 1;
        }
        child = key->child;
        if ((IxParent(index, (*(long far *)page), (char far *)&parentNo)) ==
            -1) {
            return -1;
        }
        if (!(parent = (char far *)CacheRead(cache, parentNo))) {
            IxError = 6;
        failed:
            IxErrorSite = 21;
            return -1;
        }
        separator.data = (parent + (*(int far *)(parent + 16)));
        separator.size = (*(int far *)(parent + 18));
        separator.record = (*(long far *)(parent + 20));
        separator.flags = key->flags;
        separator.child = (*(long far *)page);
        key = &separator;
        slot = 0;
        (*(long far *)page) = child;
    }
    if ((IxSlotSpace(index, key, page, slot, (char far *)&offset)) == 1) {
        IxOpenGap(key, page, slot, offset);
    } else {
        offset =
            ((*(int far *)(page + 12)) == slot
                 ? (*(int far *)(*(char far **)(index + 4)))
                 : (*(int far *)(page +
                                 ((*(long far *)page) == -1L ? slot << 3
                                                             : slot * 12) +
                                 16)));
        offset -= key->size;
        IxOpenGap(key, page, slot, offset);
        IxStoreKey(index, key, page, slot, offset);
    }
    if (parent && (CacheRelease(cache, parent)) == -1) {
        IxError = 9;
        goto failed;
    }
    return 1;
}
