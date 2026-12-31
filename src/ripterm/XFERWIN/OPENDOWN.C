/* Open download. */

extern long TransferPath;  /* Shared by OpenDownload and OpenUpload */
extern char ReceivedList[];  /* Shared by ReceivedFile and OpenDownload */
extern long ReceivedTail;  /* Referenced by OpenDownload */
extern int XferwinValue4;  /* Xferwin value 4 shared across routines */
extern char XferwinFmtSS[];  /* Format template for OpenDownload */
extern char XferwinTxtRiptermHlp[];  /* Display text for OpenDownload */
extern char XferwinTxtRiptermHl2[];  /* Display text for OpenDownload */
extern char XferwinTxtW[];  /* Display text for OpenDownload */
extern char XferwinTxtText[];  /* Display text for OpenDownload */
extern int far farfree();
extern long far fopen();
extern int far sprintf();
extern int far strcmp();
extern int far strcpy();
extern int far strlen();
extern int far strupr();
extern long far FindNoCase();
extern long far GetMemory();
extern long far IconPath();
extern long far ListAdd();
extern int far ListDelete();
extern int far fnsplit();

/* Local call target for BCC. The object joiner resolves SameFile in its own module. */
int far SameFile() { }

/* Open download. Return TransferPath. */
long far OpenDownload(long transfer, long path, long mode)
{
    int i;
    long offset;  /* Result from IconPath */
    long length;  /* Result from GetMemory */
    char buf[10];  /* Working buffer */
    char buf2[6];  /* Buffer 2 */

    i = 0;
    if (transfer) ;
    XferwinValue4 = -1;
    fnsplit(path, 0L, 0L, buf, buf2);
    sprintf(path, XferwinFmtSS, buf, buf2);
    strupr(path);
    if (!(strcmp(path, XferwinTxtRiptermHlp))) {
        sprintf(path, XferwinTxtRiptermHl2);
        offset = path;
    } else {
        offset = IconPath(path);
    }
    if ((FindNoCase(mode, XferwinTxtW) || FindNoCase(mode, XferwinTxtText))
        && !(SameFile(ReceivedList, offset))) {
        i = 1;
        if (!(length = GetMemory((strlen(offset)) + 1))) {
            return 0L;
        }
        strcpy(length, offset);
        if (!(ListAdd(ReceivedList, length))) {
            farfree(length);
            return 0L;
        }
    }
    if (!(TransferPath = fopen(offset, mode))) {
        if (i) {
            ListDelete(ReceivedList, ReceivedTail, 1);
            farfree(length);
        }
        return 0L;
    }
    return TransferPath;
}
