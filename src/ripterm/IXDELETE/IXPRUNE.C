/* Index prune. */

extern int IxError;
extern int IxErrorSite;
extern int far IxRemoveChild();
extern int far IxDeletePage();
extern long far IxFollow();
extern int far IxChild();

int far IxPrune(index, key, page, parent, slot)
    long index;
    long key;
    long page;
    long parent;
    int slot;
{
    int result2;
    int result;
    long slotNo;
    long child;

    if ((slotNo = IxFollow(index, key, page, (char far *)&result)) == (-1L)) {
        return -1;
    }
    if ((IxChild(index, slotNo, (char far *)&child)) == (-1)) {
        return -1;
    }
    if (child == (-1L)) {
        if ((result2 = IxDeletePage(index, key, slotNo, page, result)) !=
            (-1)) {
            goto check;
        }
        return -1;
    }
    if (!child) {
        IxError = 20;
        IxErrorSite = 27;
        return -1;
    }
    if ((result2 = IxPrune(index, key, slotNo, page, result)) == (-1)) {
        return -1;
    }
check:;
    if (result2 == 3) {
        result2 = IxRemoveChild(index, page, result, parent, slot);
    }
    return result2;
}
