/* Index new handle. */

extern long IxHandles;  /* Index handles shared across routines */
extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern long far malloc();

/* Handle new handle in the index tree. Calls malloc. */
long far IxNewHandle(long index, long page)
{
    char far *pagePtr;  /* Result from malloc */

    if (!(pagePtr = (char far *)malloc(28))) {
        IxError = 5;
        IxErrorSite = 11;
        return 0L;
    }
    (*(long far *)pagePtr) = IxHandles;
    IxHandles = (*(long *)&pagePtr);
    (*(long far *)(pagePtr + 4)) = page;
    (*(long far *)(pagePtr + 8)) = index;
    (*(int far *)(pagePtr + 12)) = -2;
    (*(long far *)(pagePtr + 14)) = -1L;
    (*(int far *)(pagePtr + 18)) = -1;
    (*(int far *)(pagePtr + 20)) = -1;
    (*(long far *)(pagePtr + 22)) = -1L;
    (*(int far *)(pagePtr + 26)) = -1;
    return pagePtr;
}
