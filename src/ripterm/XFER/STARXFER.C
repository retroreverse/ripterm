/* Set up the transfer buffer and protocol defaults. */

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

extern char XferTxtFailedAllocateXfer[];
extern void *far AllocXfer(int);
extern void far XferLog(Transfer *, char *);
extern void far EndXfer(Transfer *);
extern int far AbortXfer(Transfer *);

int far StartXfer(Transfer *xfer)
{
    xfer->error = 0;
    xfer->sent = 0;
    xfer->received = 0;
    xfer->file = 0;
    xfer->limit = -1;
    xfer->last = -1;
    xfer->block = 1L;
    xfer->size = -1L;

    if (xfer->protocol == 5 || xfer->protocol == 6)
        xfer->buffer = AllocXfer(128);
    else
        xfer->buffer = AllocXfer(1024);
    if (!xfer->buffer) {
        XferLog(xfer, XferTxtFailedAllocateXfer);
        xfer->error = -601;
        EndXfer(xfer);
        return 0;
    }
    if (xfer->protocol <= 4)
        xfer->check = -1;
    if (xfer->protocol == 7)
        xfer->param.offset = -1L;
    if (xfer->protocol == 5) {
        xfer->param.packet.length = 94;
        xfer->delay = 10;
        xfer->pad = 0;
        xfer->padChar = 0;
        xfer->end = 13;
        xfer->quote = '#';
        xfer->param.packet.padding = 0;
        xfer->binary = 'N';
        xfer->repeat = 0;
        xfer->block = 0L;
    }
    xfer->port->error = 0;
    if (AbortXfer(xfer))
        return 0;
    return 1;
}
