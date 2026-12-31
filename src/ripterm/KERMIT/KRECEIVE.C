/* Receive files with Kermit. */

#include <stdarg.h>

#pragma option -a-
typedef struct {
    int (far *next)();
    char info[144];
    int year, month, day, hour, minute, second;
} FileList;

typedef struct {
    FileList far *files;
    char far *name;
    long packet, position, size, date;
    void far *progress, far *notify;
    char far *input, far *output;
    void far *port;
    int escape, result, error, length, block, sequence;
    int flags;
    char state[4];
    int retries;
    char protocol, sending, batch;
    int limit, quoting, attributes;
    char timeout, padding, pad, eol, control, requested;
    char prefix, repeat, offered, repeatChar, capabilities;
    char spare[6];
} Transfer;
#pragma option -a.

extern char KEmpty[];
extern int EscapeKeyCode;
extern int far strcpy();
extern int far KReceive();

int far KermitReceive(void far *port, void far *progress,
                      void far *notify, ...)
{
    int errorsOnly, done;
    va_list args;
    int option;
    Transfer x;
    char path[82];

    errorsOnly = 0;
    x.port = port;
    x.name = path;
    strcpy(x.name, KEmpty);
    x.size = 0;
    x.result = 0;
    x.progress = progress;
    x.notify = notify;
    x.escape = EscapeKeyCode;
    x.protocol = 5;
    x.batch = 1;
    x.prefix = 'Y';
    x.repeat = -1;
    x.attributes = 0;
    x.flags = 0;
    x.files = 0;
    va_start(args, notify);
    done = 0;
    while (!done) {
        option = va_arg(args, int);
        switch (option) {
        case 0:
            done = 1;
            break;
        case 1003:
            x.attributes = 1;
            break;
        case 1004:
            x.repeat = 0;
            break;
        case 1005:
            x.batch = 0;
            break;
        case 1006:
            x.flags = 1;
            break;
        case 1007:
            x.escape = va_arg(args, int);
            break;
        case 1016:
            errorsOnly = 1;
            break;
        default:
            return -7;
        case 1001:
            break;
        }
    }
    va_end(args);

    KReceive(&x);
    if (!errorsOnly && !x.error) {
        return x.result;
    }
    return x.error;
}
