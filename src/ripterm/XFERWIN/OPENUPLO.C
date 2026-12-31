/* Open upload. */

extern int errno;  /* Shared by SysError and OpenUpload */
extern char RecoveryOff;  /* Recovery off shared across routines */
extern char DownloadDir[];  /* Download directory shared across routines */
extern long TransferPath;  /* Shared by OpenDownload and OpenUpload */
extern char UploadList[];  /* Upload list shared across routines */
extern long UploadTail;  /* Upload tail shared across routines */
extern int XferwinValue4;  /* Xferwin value 4 shared across routines */
extern int XferMode;  /* Transfer mode shared across routines */
extern char XferwinFmtSS[];  /* Format template for OpenDownload */
extern char XferwinTxtW[];  /* Display text for OpenDownload */
extern char XferwinTxtText[];  /* Display text for OpenDownload */
extern char OpenUploadBuf[];  /* Working buffer used by OpenUpload */
extern int far farfree();
extern long far fopen();
extern int far sprintf();
extern int far strcpy();
extern int far strlen();
extern int far strupr();
extern long far FindNoCase();
extern long far GetMemory();
extern long far UniqueName();
extern long far ListAdd();
extern int far ListDelete();
extern int far fnmerge();
extern int far fnsplit();

/* Local call target for BCC. The object joiner resolves SameFile in its own module. */
int far SameFile() { }

/* Open upload. Return TransferPath. */
long far OpenUpload(long transfer, long path, long mode)
{
    int i, j;
    long offset;  /* Result from UniqueName */
    long length;  /* Result from GetMemory */
    char buf[4];  /* Working buffer */
    char buf2[10];  /* Buffer 2 */
    char buf3[6];  /* Buffer 3 */
    char far *ptr;  /* Local copy of OpenUploadBuf */
    char buf4[66];  /* Buffer 4 */

    i = 0;
    j = 0;
    ptr = OpenUploadBuf;
    if (transfer) ;
    XferwinValue4 = -1;
    fnsplit(DownloadDir, buf, buf4, 0L, 0L);
    fnsplit(path, 0L, 0L, buf2, buf3);
    fnmerge(ptr, buf, buf4, buf2, buf3);
    sprintf(path, XferwinFmtSS, buf2, buf3);
    if (!XferMode || RecoveryOff != 0) {
        offset = UniqueName(ptr);
        if (offset != (*(long *)&ptr)) {
            fnsplit(offset, 0L, 0L, buf2, buf3);
            sprintf(path, XferwinFmtSS, buf2, buf3);
        }
    } else {
    resume:;
        offset = (*(long *)&ptr);
    }
    strupr(offset);
    if ((FindNoCase(mode, XferwinTxtW) || FindNoCase(mode, XferwinTxtText))
        && !(SameFile(UploadList, offset))) {
        i = 1;
        if (!(length = GetMemory((strlen(offset)) + 1))) {
            return 0L;
        }
        strcpy(length, offset);
        if (!(ListAdd(UploadList, length))) {
            farfree(length);
            return 0L;
        }
    }
    if (!(TransferPath = fopen(offset, mode))) {
        if (i) {
            ListDelete(UploadList, UploadTail, 1);
        }
        if (errno == 2 && !j) {
            j = 1;
            strcpy(ptr, path);
            goto resume;
        }
        return 0L;
    }
    return TransferPath;
}
