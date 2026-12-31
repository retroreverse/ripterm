/* Index new file. */

extern long IxFiles;
extern int IxError;
extern int IxErrorSite;
extern long far malloc();
extern int far strcpy();
extern int far strlen();

long far IxNewFile(long index)
{
    char far *pagePtr;

    if (!(pagePtr = (char far *)malloc((strlen(index)) + 38))) {
        IxError = 5;
        IxErrorSite = 6;
        return 0L;
    }
    (*(long far *)(pagePtr + 26)) = IxFiles;
    IxFiles = (*(long *)&pagePtr);
    (*(int far *)(pagePtr + 30)) = 0;
    (*(long far *)(pagePtr + 32)) = 0L;
    strcpy(pagePtr + 36, index);
    return pagePtr;
}
