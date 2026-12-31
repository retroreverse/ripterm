/* Look for the next header pad. */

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
extern int RxEmpty(void *);
extern int AbortXfer(Transfer *);
extern int GetTimed(void *, long);
extern void EndXfer(Transfer *);
extern char ZTxtGetpadTimeoutOnZpa[], ZTxtGetpadRemoteEndSen[];
extern char ZTxtGetpadIncomingGarb[], ZTxtGetpadExceededGarb[];

int ZGetPad(Transfer *xfer)
{
    int timeouts;
    volatile int ch;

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
