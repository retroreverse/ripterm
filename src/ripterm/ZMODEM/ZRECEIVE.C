/* Set up a ZMODEM receive. */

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


#include <stdarg.h>

extern int EscapeKeyCode;
extern void ZReceive(Transfer *);

int ZmodemReceive(void *port, void *notify, void *context, ...)
{
    va_list args;
    int option, done, report = 0;
    Transfer xfer;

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
