/* Identify and read a frame header. */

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
extern int ZGetPad(Transfer *);
extern int ZHeaderType(Transfer *);
extern int ZHexHeader(Transfer *);
extern int ZBinHeader(Transfer *);
extern int ZLongHeader(Transfer *);
extern char ZTxtGetpadExceededGarb[], ZReadHeaderData[];
extern char ZFmtReadframeheaderHea[], ZFmtReadframeheaderFra[];

int ZReadHeader(Transfer *xfer, int once)
{
    int type;

    xfer->garbage = 0;
    for (;;) {
        if (!ZGetPad(xfer)) {
            xfer->format = -8;
            if (xfer->error < 0)
                return xfer->error;
        } else
            xfer->format = ZHeaderType(xfer);
        switch (xfer->format) {
        case 'B':
            type = ZHexHeader(xfer);
            break;
        case 'A':
            type = ZBinHeader(xfer);
            break;
        case 'C':
            type = ZLongHeader(xfer);
            break;
        case 0:
            if (xfer->garbage >= 2048) {
                XferLog(xfer, ZTxtGetpadExceededGarb);
                type = -1;
            } else
                type = 99;
            break;
        default:
            if (xfer->format >= 32 && xfer->format <= 126)
                XferLog(xfer, ZReadHeaderData, xfer->format);
            else
                XferLog(xfer, ZFmtReadframeheaderHea, xfer->format);
            type = -1;
        }
        if (type < 0) {
            XferLog(xfer, ZFmtReadframeheaderFra, type);
            if (xfer->error < 0)
                return xfer->error;
            xfer->total++;
            if (++xfer->failures >= 10) {
                xfer->error = -610;
                return xfer->error;
            }
            if (once)
                return type;
        } else if (type >= 0 && type != 99)
            return type;
    }
}
