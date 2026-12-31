/* Send a frame starting at the current position. */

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
extern char ZFmtSenddataframeSendi[];  /* Format template for ZSendFrame */
extern char *AllocPort(int);
extern void FreePort(void *);
extern int ZPutBinary(Transfer *, char, char *);
extern int ZPutData(Transfer *, int, char);
extern int AbortXfer(Transfer *);

/* Local call target for BCC. The object joiner resolves ZBackChannel in its own module. */
int ZBackChannel(Transfer *xfer) { }
/* Local call target for BCC. The object joiner resolves ZReadFile in its own module. */
int ZReadFile(Transfer *xfer) { }

/* Send a frame starting at the current position. Uses AllocPort and ZPutData. */
void ZSendFrame(Transfer *xfer)
{
    int i;
    char *header = 0;  /* Result from AllocPort */
    int last;  /* Result from ZReadFile */

    header = AllocPort(4);
    if (!header)
        return;
    xfer->garbage = 0;
    if (ZBackChannel(xfer)) {
        if (header)
            FreePort(header);
        return;
    }
    for (i = 0; i < 4; i++)
        header[i] = (xfer->position >> (i * 8)) & 255;
    xfer->type = 0;
    ZPutBinary(xfer, 10, header);
    if (xfer->error < 0) {
        if (header)
            FreePort(header);
        return;
    }
    do {
        if (AbortXfer(xfer))
            return;
        if (ZBackChannel(xfer)) {
            if (header)
                FreePort(header);
            return;
        }
        XferLog(xfer, ZFmtSenddataframeSendi, xfer->position);
        last = ZReadFile(xfer);
        if (xfer->block)
            last = 1;
        if (last)
            ZPutData(xfer, xfer->used, 'k');
        else
            ZPutData(xfer, xfer->used, 'i');
        if (xfer->error < 0) {
            if (header)
                FreePort(header);
            return;
        }
        xfer->packets++;
        if (last) {
            if (header)
                FreePort(header);
            return;
        }
    } while (1);
}
