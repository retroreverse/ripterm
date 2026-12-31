/* Request the receiver parameters. */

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


extern char ZHeader[], ZTxtOpenlinkErrorSendi[], ZTxtOpenlinkGotZrinit[];  /* Used together in ZOpenLink */
extern char ZFmtOpenlinkGotDInstea[];  /* Format template for ZOpenLink */
extern int ZPutHex(Transfer *, char, char *);
extern int ZReadHeader(Transfer *, int);
extern void XferLog(Transfer *, char *, ...);

/* Handle the ZMODEM open link step. Uses ZPutHex and ZReadHeader. */
int ZOpenLink(Transfer *xfer)
{
    register int type;  /* Result from ZReadHeader */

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
