/* New file list. */

extern long far AllocPort();
extern int far FreePort();
extern int far BuildFileList();
extern int far FreeFileList();

/* Determine the new file list. Calls AllocPort and FreePort. */
long far NewFileList(long data, int count)
{
    char far *ptr;  /* Result from AllocPort */
    char far *ptr2;  /* Result from AllocPort */

    ptr = (char far *)AllocPort(160);
    if (!ptr) {
        return 0L;
    }
    ptr2 = (char far *)AllocPort(581);
    if (!ptr2) {
        FreePort(ptr);
        return 0L;
    }
    (*(long far *)ptr) = BuildFileList;
    (*(long far *)(ptr + 4)) = FreeFileList;
    (*(long far *)(ptr2 + 430)) = data;
    (*(int far *)(ptr2 + 575)) = 0;
    (*(int far *)(ptr2 + 577)) = 0;
    (*(int far *)(ptr2 + 579)) = count;
    (*(long far *)(ptr + 8)) = (*(long *)&ptr2);
    return ptr;
}
