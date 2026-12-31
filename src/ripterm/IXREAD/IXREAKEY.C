/* Current key data. */

extern int IxError;
extern int IxOperation;
extern int IxErrorSite;
extern int far memmove();
extern int far IxValidFile();
extern int far IxValid();
extern long far CacheRead();
extern int far CacheRelease();

int far IxReadKey(char far *index, char far *buffer, int length)
{
    int value;
    char far *pagePtr;
    char far *pagePtr2;
    char far *pagePtr3;
    long offset;

    IxOperation = 12;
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
    resume:;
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
    pagePtr3 = pagePtr + (value << 3) + 16;
    memmove(buffer, pagePtr + (*(int far *)pagePtr3), ((*(int far *)(pagePtr3
        + 2)) < length ? (*(int far *)(pagePtr3 + 2)) : length));
    if ((*(int far *)(pagePtr3 + 2)) < length) {
        (*(char far *)(buffer + (*(int far *)(pagePtr3 + 2)))) = 0;
    }
    if ((CacheRelease(offset, pagePtr)) == (-1)) {
        IxError = 9;
        goto resume;
    }
    return 1;
}
