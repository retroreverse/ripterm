/* Send a frame starting at the current position. */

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
extern char ZFmtSenddataframeSendi[];
extern char *AllocPort(int);
extern void FreePort(void *);
extern int ZPutBinary(Transfer *, char, char *);
extern int ZPutData(Transfer *, int, char);
extern int AbortXfer(Transfer *);

int ZBackChannel(Transfer *xfer) { }
int ZReadFile(Transfer *xfer) { }

void ZSendFrame(Transfer *xfer)
{
    int i;
    char *header = 0;
    int last;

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
