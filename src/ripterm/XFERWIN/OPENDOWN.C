/* Open download. */

extern long TransferPath;
extern char ReceivedList[];
extern long ReceivedTail;
extern int XferwinValue4;
extern char XferwinFmtSS[];
extern char XferwinTxtRiptermHlp[];
extern char XferwinTxtRiptermHl2[];
extern char XferwinTxtW[];
extern char XferwinTxtText[];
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

int far SameFile() { }

long far OpenDownload(long transfer, long path, long mode)
{
    int i;
    long offset;
    long length;
    char buf[10];
    char buf2[6];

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
