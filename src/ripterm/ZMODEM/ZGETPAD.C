/* Look for the next header pad. */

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
extern int RxEmpty(void *);
extern int AbortXfer(Transfer *);
extern int GetTimed(void *, long);
extern void EndXfer(Transfer *);
extern char ZTxtGetpadTimeoutOnZpa[], ZTxtGetpadRemoteEndSen[];  /* Used together in ZGetPad */
extern char ZTxtGetpadIncomingGarb[], ZTxtGetpadExceededGarb[];  /* Used together in ZGetPad */

/* Look for the next header pad. Uses RxEmpty and EndXfer. */
int ZGetPad(Transfer *xfer)
{
    int timeouts;  /* Timeouts */
    volatile int ch;  /* Result from GetTimed */

    xfer->cans = 0;
    timeouts = 0;
    for (;;) {
        if (RxEmpty(xfer->port) && AbortXfer(xfer))
            return 0;
        switch (GetTimed(xfer->port, 1000L)) {
        case '*':
            return 1;
        case -8:
            timeouts++;
            if (timeouts >= 10) {
                XferLog(xfer, ZTxtGetpadTimeoutOnZpa);
                return 0;
            }
            if (AbortXfer(xfer))
                return 0;
            break;
        case 24:
            xfer->cans++;
            timeouts = 0;
            if (xfer->cans >= 5) {
                xfer->error = -606;
                XferLog(xfer, ZTxtGetpadRemoteEndSen);
                EndXfer(xfer);
                return 0;
            }
            if (AbortXfer(xfer))
                return 0;
            if ((ch = GetTimed(xfer->port, 120L)) == 24)
                xfer->cans++;
            else
                xfer->garbage++;
            break;
        default:
            timeouts = 0;
            xfer->cans = 0;
            xfer->garbage++;
            if (!(xfer->garbage & 511))
                XferLog(xfer, ZTxtGetpadIncomingGarb);
            if (!(xfer->garbage & 255) && AbortXfer(xfer))
                return 0;
        }
        if (xfer->garbage >= 2048) {
            XferLog(xfer, ZTxtGetpadExceededGarb);
            return 0;
        }
    }
}
