/* Send the file description and wait for a starting position. */

#pragma option -a-

typedef struct {
    void *files;  /* Files */
    char *name;  /* Name string */
    long packets, position;  /* Packets, Position */
    long length;  /* Data length */
    long stamp;  /* Stamp */
    void *notify, *context;  /* Notify, Context */
    unsigned char *data;  /* Payload */
    void *file;  /* File reference */
    void *port;  /* Port reference */
    int escape, count, error, used;  /* Escape, Element count, Error code, Used */
    char status[4];  /* Operation status */
    int resume, timeout, total, failures;  /* Resume, Timeout limit, Running total, Failures */
    unsigned char flags, sending, stripPath;  /* Option bits, Sending, Strip path */
    int cans, garbage;  /* Cans, Garbage */
    int capabilities, block, limit, type;  /* Capabilities, Block, Upper bound, Type code */
    unsigned char header[4];  /* Header */
    int format, recover, throttle;  /* Format string, Recover, Throttle */
    char reserved[1];  /* Reserved */
} Transfer;


extern void XferLog(Transfer *, char *, ...);
extern char ZTxtSendingCrc32[], ZSendFileData2[], ZHeader[];  /* Used together in ZSendFile */
extern char ZTxtSendfileReceivedZs[], ZFmtSendfileReadFrameT[];  /* Used together in ZSendFile */
extern int ZPutBinary(Transfer *, char, char *);
extern int ZPutData(Transfer *, int, char);
extern int ZReadHeader(Transfer *, int);

/* Send the file description and wait for a starting position. Called by ZSend. */
int ZSendFile(Transfer *xfer)
{
    register int type;  /* Result from ZReadHeader */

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
