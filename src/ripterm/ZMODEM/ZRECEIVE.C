/* Set up a ZMODEM receive. */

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


#include <stdarg.h>

extern int EscapeKeyCode;  /* Escape key code shared across routines */
extern void ZReceive(Transfer *);

/* Set up a ZMODEM receive. Calls ZReceive. */
int ZmodemReceive(void *port, void *notify, void *context, ...)
{
    va_list args;
    int option, done, report = 0;  /* Result from va_arg, Done, Report */
    Transfer xfer;  /* Passed to ZReceive */

    xfer.port = port;
    xfer.name = 0;
    xfer.length = 0;
    xfer.count = 0;
    xfer.notify = notify;
    xfer.context = context;
    xfer.escape = EscapeKeyCode;
    xfer.flags = 7;
    xfer.stripPath = 1;
    xfer.resume = 0;
    xfer.files = 0;
    xfer.recover = 0;
    xfer.throttle = 0;
    va_start(args, context);
    done = 0;
    while (!done) {
        option = va_arg(args, int);
        switch (option) {
        case 0:
            done = 1;
            break;
        case 1001:
            break;
        case 1005:
            xfer.stripPath = 0;
            break;
        case 1006:
            xfer.resume = 1;
            break;
        case 1007:
            xfer.escape = va_arg(args, int);
            break;
        case 1013:
            xfer.recover = 1;
            break;
        case 1014:
            xfer.throttle = 1;
            break;
        case 1016:
            report = 1;
            break;
        default:
            return -7;
        }
    }
    va_end(args);
    ZReceive(&xfer);
    if (!report && !xfer.error)
        return xfer.count;
    return xfer.error;
}
