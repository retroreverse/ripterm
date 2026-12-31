/* Send files with Kermit. */

#include <stdarg.h>

#pragma option -a-
typedef struct {
    int (far *next)();  /* Next callback */
    char info[144];  /* Info */
    int year, month, day, hour, minute, second;  /* Year, Month, Day, Hour, Minute, Second */
} FileList;

typedef struct {
    FileList far *files;  /* Files */
    char far *name;  /* Name string */
    long packet, position, size, date;  /* Packet, Position, Storage size, Date */
    void far *progress, far *notify;  /* Progress, Notify */
    char far *input, far *output;  /* Input buffer, Output buffer */
    void far *port;  /* Port reference */
    int escape, result, error, length, block, sequence;  /* Escape, Return value, Error code, Data length, Block, Sequence */
    int flags;  /* Option bits */
    char state[4];  /* State */
    int retries;  /* Retries */
    char protocol, sending, batch;  /* Protocol, Sending, Batch */
    int limit, quoting, attributes;  /* Upper bound, Quoting, Attributes */
    char timeout, padding, pad, eol, control, requested;  /* Timeout limit, Padding, Layout padding, End of line, Control, Requested */
    char prefix, repeat, offered, repeatChar, capabilities;  /* Prefix, Repeat, Offered, Repeat character, Capabilities */
    char spare[6];  /* Spare */
} Transfer;
#pragma option -a.

extern int EscapeKeyCode;  /* Escape key code shared across routines */
extern void far * far NewFileList();
extern int far KSend();

/* Send kermit. Calls NewFileList and KSend. */
int far KermitSend(void far *port, char far *name, void far *progress,
                   void far *notify, ...)
{
    int done, listMode, errorsOnly;  /* Done, List mode, Errors only */
    va_list args;
    int option;  /* Result from va_arg */
    Transfer x;

    errorsOnly = 0;
    x.port = port;
    x.name = name;
    x.progress = progress;
    x.notify = notify;
    x.escape = EscapeKeyCode;
    x.protocol = 5;
    x.size = 0;
    x.result = 0;
    x.batch = 1;
    x.prefix = 'N';
    x.attributes = 0;
    x.repeat = 1;
    x.repeatChar = '~';
    x.flags = 0;
    listMode = 0;
    va_start(args, notify);
    done = 0;
    while (!done) {
        option = va_arg(args, int);
        switch (option) {
        case 0:
            done = 1;
            break;
        case 1002:
            x.prefix = '&';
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
        case 1009:
            listMode = 1;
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

    x.files = NewFileList(name, listMode);
    KSend(&x);
    if (!errorsOnly && !x.error) {
        return x.result;
    }
    return x.error;
}
