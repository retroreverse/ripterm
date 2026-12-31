/* Identify and read a frame header. */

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
extern int ZGetPad(Transfer *);
extern int ZHeaderType(Transfer *);
extern int ZHexHeader(Transfer *);
extern int ZBinHeader(Transfer *);
extern int ZLongHeader(Transfer *);
extern char ZTxtGetpadExceededGarb[], ZReadHeaderData[];  /* Used together in ZReadHeader */
extern char ZFmtReadframeheaderHea[], ZFmtReadframeheaderFra[];  /* Used together in ZReadHeader */

/* Identify and read a frame header. Uses ZGetPad and XferLog. */
int ZReadHeader(Transfer *xfer, int once)
{
    int type;  /* Result from ZHexHeader */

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
