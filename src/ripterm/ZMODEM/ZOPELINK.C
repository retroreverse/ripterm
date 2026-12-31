/* Request the receiver parameters. */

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


extern char ZHeader[], ZTxtOpenlinkErrorSendi[], ZTxtOpenlinkGotZrinit[];
extern char ZFmtOpenlinkGotDInstea[];
extern int ZPutHex(Transfer *, char, char *);
extern int ZReadHeader(Transfer *, int);
extern void XferLog(Transfer *, char *, ...);

int ZOpenLink(Transfer *xfer)
{
    register int type;

    if (ZPutHex(xfer, 0, ZHeader) < 0) {
        XferLog(xfer, ZTxtOpenlinkErrorSendi);
        return 0;
    }
    for (;;) {
        if ((type = ZReadHeader(xfer, 0)) == 1) {
            XferLog(xfer, ZTxtOpenlinkGotZrinit);
            xfer->limit = (xfer->header[0] & 255)
                        + ((xfer->header[1] << 8) & 0xff00);
            xfer->capabilities = xfer->header[3];
            return 1;
        }
        XferLog(xfer, ZFmtOpenlinkGotDInstea, type);
        xfer->total++;
        if (++xfer->failures >= 10)
            xfer->error = -610;
        if (xfer->error < 0)
            return 0;
    }
}
