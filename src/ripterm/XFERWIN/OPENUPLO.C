/* Open upload. */

extern int errno;
extern char RecoveryOff;
extern char DownloadDir[];
extern long TransferPath;
extern char UploadList[];
extern long UploadTail;
extern int XferwinValue4;
extern int XferMode;
extern char XferwinFmtSS[];
extern char XferwinTxtW[];
extern char XferwinTxtText[];
extern char OpenUploadBuf[];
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

int far SameFile() { }

long far OpenUpload(long transfer, long path, long mode)
{
    int i, j;
    long offset;
    long length;
    char buf[4];
    char buf2[10];
    char buf3[6];
    char far *ptr;
    char buf4[66];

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
