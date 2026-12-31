/* Index child slot. */

extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxChild();

/* Handle child slot in the index tree. Calls IxChild. */
int far IxChildSlot(long index, char far *page, int key, char far *slot)
{
    if ((*(int far *)(page + 12)) > key) {
        (*(long far *)slot) = (*(long far *)(page + (key * 12) + 24));
    } else {
        if (!(*(long far *)(page + 8))) {
            (*(long far *)slot) = 0L;
        } else {
            if ((IxChild(index, (*(long far *)(page + 8)), slot)) == (-1)) {
                IxErrorSite = 42;
                return -1;
            }
        }
    }
    return 1;
}
