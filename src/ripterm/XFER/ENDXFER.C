/* Finish a transfer and release its buffers and file list. */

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

extern char *XferLabel1Ptr;  /* Referenced by EndXfer */
extern void far CloseStamped(Transfer *);
extern int far WriteTimed(Transfer *, char *, int);
extern int far WaitMillis(Port *, long);
extern void far FreeXfer(void *);

/* Finish a transfer and release its buffers and file list. */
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
