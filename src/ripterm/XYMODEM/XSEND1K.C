/* Send files with XMODEM-1K. */

#include <stdarg.h>
#include <stdio.h>

#pragma option -a-
typedef struct {
    int (far *next)();  /* Next callback */
    char info[8], name[128];  /* Info, Name string */
    long size, date;  /* Storage size, Date */
} FileList;

typedef struct {
    char info[10];  /* Info */
    int error;  /* Error code */
    char state[50];  /* State */
    long (far *pending)();  /* Pending callback */
    long (far *read)();  /* Read callback */
    long (far *available)();  /* Available callback */
} Port;

typedef struct {
    FileList far *files;  /* Files */
    char far *name;  /* Name string */
    long block, position, size, date;  /* Block, Position, Storage size, Date */
    void far *progress, far *notify;  /* Progress, Notify */
    char far *data;  /* Payload */
    FILE far *stream;  /* Stream */
    Port far *port;  /* Port reference */
    int escape, result, error, length, check, number;  /* Escape, Return value, Error code, Data length, Check, Entry number */
    int flags, status, errors, retries;  /* Option bits, Operation status, Errors, Retries */
    char protocol, sending, strip;  /* Protocol, Sending, Strip */
    long timeout;  /* Timeout limit */
    int type;  /* Type code */
    char crc, spare[15];  /* CRC, Spare */
} Transfer;
#pragma option -a.

extern int EscapeKeyCode;  /* Escape key code shared across routines */
extern void far * far NewFileList();
extern int far SendBlocks();

/* Determine the X send1 k. Calls NewFileList and SendBlocks. */
int far XSend1K(void far *port, char far *name, void far *progress,
                void far *notify, ...)
{
    int done, errorsOnly;  /* Done, Errors only */
    va_list args;
    int option;  /* Result from va_arg */
    Transfer x;

    errorsOnly = 0;
    x.port = port;
    x.size = 0;
    x.progress = progress;
    x.notify = notify;
    x.escape = EscapeKeyCode;
    x.protocol = 1;
    x.crc = 1;
    x.timeout = 10000L;
    x.flags = 0;
    x.date = -1L;
    va_start(args, notify);
    done = 0;
    while (!done) {
        option = va_arg(args, int);
        switch (option) {
        case 0:
            done = 1;
            break;
        case 1006:
            x.flags = 1;
            break;
        case 1007:
            x.escape = va_arg(args, int);
            break;
        case 1011:
            x.protocol = 3;
            break;
        case 1015:
            x.timeout = va_arg(args, long);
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

    x.files = NewFileList(name, 0);
    SendBlocks(&x);
    if (!errorsOnly && !x.error) {
        return x.result;
    }
    return x.error;
}
