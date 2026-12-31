/* Set up the transfer buffer and protocol defaults. */

typedef struct {
    char driver[10];  /* Driver */
    int error;  /* Error code */
    char mode[6];  /* File open mode */
    int (far *read)();  /* Read callback */
    char control[48];  /* Control */
    long (far *pending)();  /* Pending callback */
} Port;

typedef struct {
    void *first;  /* First */
    void (far *close)();  /* Close callback */
} FileList;

typedef struct {
    FileList *list;  /* List */
    long count, block, size, position, stamp, start, elapsed;  /* Element count, Block, Storage size, Position, Stamp, Starting position, Elapsed */
    void *buffer, *file;  /* Working storage, File reference */
    Port *port;  /* Port reference */
    long timeout;  /* Timeout limit */
    int error, last, retries, limit, flags, state, sent, received;  /* Error code, Last, Retries, Upper bound, Option bits, State, Sent, Received */
    char protocol;  /* Protocol */
    int mode;  /* Operating mode */
    union {
        long offset;  /* Displacement */
        struct {
            int length, padding;  /* Data length, Padding */
        } packet;
    } param;
    int check;  /* Check */
    char delay, pad, padChar, end, quote, binary, spare[4], repeat;  /* Delay, Layout padding, Pad character, End, Quote, Binary, Spare, Repeat */
} Transfer;

extern char XferTxtFailedAllocateXfer[];  /* Display text for StartXfer */
extern void *far AllocXfer(int);
extern void far XferLog(Transfer *, char *);
extern void far EndXfer(Transfer *);
extern int far AbortXfer(Transfer *);

/* Set up the transfer buffer and protocol defaults. Uses AllocXfer and AbortXfer. */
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
