/* Free file list. */

extern int far FreePort();

int far FreeFileList(char far *list)
{
    FreePort((*(long far *)(list + 8)));
    FreePort(list);
    return 0;
}
