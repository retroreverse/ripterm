/* Index new file. */

extern long IxFiles;  /* Index files shared across routines */
extern int IxError;  /* Index error shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern long far malloc();
extern int far strcpy();
extern int far strlen();

/* Handle new file in the index tree. Uses malloc and strcpy. */
long far IxNewFile(long index)
{
    char far *pagePtr;  /* Result from malloc */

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
