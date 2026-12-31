/* Finish a transfer and release its buffers and file list. */

typedef struct {
    char driver[10];
    int error;
    char mode[6];
    int (far *read)();
    char control[48];
    long (far *pending)();
} Port;

typedef struct {
    void *first;
    void (far *close)();
} FileList;

typedef struct {
    FileList *list;
    long count, block, size, position, stamp, start, elapsed;
    void *buffer, *file;
    Port *port;
    long timeout;
    int error, last, retries, limit, flags, state, sent, received;
    char protocol;
    int mode;
    union {
        long offset;
        struct {
            int length, padding;
        } packet;
    } param;
    int check;
    char delay, pad, padChar, end, quote, binary, spare[4], repeat;
} Transfer;

extern char *XferLabel1Ptr;
extern void far CloseStamped(Transfer *);
extern int far WriteTimed(Transfer *, char *, int);
extern int far WaitMillis(Port *, long);
extern void far FreeXfer(void *);

void far EndXfer(Transfer *xfer)
{
    CloseStamped(xfer);
    if (xfer->error) {
        if (xfer->protocol <= 4)
            WriteTimed(xfer, XferLabel1Ptr, 20);
        else if (xfer->buffer && xfer->protocol == 7)
            WriteTimed(xfer, XferLabel1Ptr, 20);
        WaitMillis(xfer->port, 1000L);
        while (xfer->port->pending(xfer->port) > 0L)
            xfer->port->read(xfer->port);
    }
    if (xfer->buffer) {
        FreeXfer(xfer->buffer);
        xfer->buffer = 0;
    }
    if (xfer->list) {
        xfer->list->close(xfer->list);
        xfer->list = 0;
    }
}
