/* Current key length. */

extern int IxError;  /* Index error shared across routines */
extern int IxOperation;  /* Index operation shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far IxValidFile();
extern int far IxValid();
extern long far CacheRead();
extern int far CacheRelease();

/* Handle key length in the index tree. Uses IxValid and CacheRelease. */
int far IxKeyLength(char far *index, char far *length)
{
    int value;
    char far *pagePtr;  /* Result from CacheRead */
    char far *pagePtr2;  /* Passed to IxValidFile */
    long offset;  /* Passed to CacheRead */

    IxOperation = 13;
    pagePtr2 = (*(char far * far *)(index + 4));
    offset = (*(long far *)(pagePtr2 + 32));
    if (!(IxValid(index)) || !(IxValidFile(pagePtr2))) {
        return -1;
    }
    if ((*(int far *)(index + 12)) != 1) {
        return (*(int far *)(index + 12));
    }
    if (!(pagePtr = (char far *)CacheRead(offset, (*(long far *)(index +
        14))))) {
        IxError = 6;
        IxErrorSite = 15;
        return -1;
    }
    value = (*(int far *)(index + 18));
    if (value < 0 || (*(int far *)(pagePtr + 12)) <= value) {
        IxError = 16;
        IxErrorSite = 15;
        CacheRelease(offset, pagePtr);
        return -1;
    }
    (*(int far *)length) = (*(int far *)(pagePtr + (value << 3) + 18));
    CacheRelease(offset, pagePtr);
    return 1;
}
