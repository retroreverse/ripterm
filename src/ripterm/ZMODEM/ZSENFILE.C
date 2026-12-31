/* Send the file description and wait for a starting position. */

#pragma option -a-

typedef struct {
    void *files;
    char *name;
    long packets, position;
    long length;
    long stamp;
    void *notify, *context;
    unsigned char *data;
    void *file;
    void *port;
    int escape, count, error, used;
    char status[4];
    int resume, timeout, total, failures;
    unsigned char flags, sending, stripPath;
    int cans, garbage;
    int capabilities, block, limit, type;
    unsigned char header[4];
    int format, recover, throttle;
    char reserved[1];
} Transfer;


extern void XferLog(Transfer *, char *, ...);
extern char ZTxtSendingCrc32[], ZSendFileData2[], ZHeader[];
extern char ZTxtSendfileReceivedZs[], ZFmtSendfileReadFrameT[];
extern int ZPutBinary(Transfer *, char, char *);
extern int ZPutData(Transfer *, int, char);
extern int ZReadHeader(Transfer *, int);

int ZSendFile(Transfer *xfer)
{
    register int type;

    xfer->block = 0;
    for (;;) {
        if (xfer->capabilities & 32)
            XferLog(xfer, ZTxtSendingCrc32);
        if (xfer->recover)
            ZPutBinary(xfer, 4, ZSendFileData2);
        else
            ZPutBinary(xfer, 4, ZHeader);
        ZPutData(xfer, xfer->used, 'k');
        if (xfer->error < 0)
            return 0;
        switch (type = ZReadHeader(xfer, 0)) {
        case 9:
            xfer->position = ((long)xfer->header[3] << 24)
                           + ((long)xfer->header[2] << 16)
                           + ((long)xfer->header[1] << 8)
                           + (unsigned)xfer->header[0];
            return 1;
        case 5:
            XferLog(xfer, ZTxtSendfileReceivedZs);
            return 0;
        default:
            if (type == 1)
                continue;
            XferLog(xfer, ZFmtSendfileReadFrameT, type);
            if (xfer->error < 0)
                return xfer->error;
            xfer->total++;
            if (++xfer->failures >= 10) {
                xfer->error = -610;
                return xfer->error;
            }
        }
    }
}
