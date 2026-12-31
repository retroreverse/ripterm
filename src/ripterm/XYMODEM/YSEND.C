/* Send files with YMODEM. */

#include <stdarg.h>
#include <stdio.h>

#pragma option -a-
typedef struct {
    int (far *next)();
    char info[8], name[128];
    long size, date;
} FileList;

typedef struct {
    char info[10];
    int error;
    char state[50];
    long (far *pending)();
    long (far *read)();
    long (far *available)();
} Port;

typedef struct {
    FileList far *files;
    char far *name;
    long block, position, size, date;
    void far *progress, far *notify;
    char far *data;
    FILE far *stream;
    Port far *port;
    int escape, result, error, length, check, number;
    int flags, status, errors, retries;
    char protocol, sending, strip;
    long timeout;
    int type;
    char crc, spare[15];
} Transfer;
#pragma option -a.

extern int EscapeKeyCode;
extern void far * far NewFileList();
extern int far SendBatch();

int far YSend(void far *port, char far *name, void far *progress,
              void far *notify, ...)
{
    int listMode, done;
    va_list args;
    int option;
    int errorsOnly;
    Transfer x;

    errorsOnly = 0;
    x.port = port;
    x.error = 0;
    x.size = 0;
    x.result = 0;
    x.progress = progress;
    x.notify = notify;
    x.escape = EscapeKeyCode;
    x.protocol = 2;
    x.strip = 1;
    x.crc = 1;
    x.timeout = 10000L;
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
        case 1005:
            x.strip = 0;
            break;
        case 1006:
            x.flags = 1;
            break;
        case 1007:
            x.escape = va_arg(args, int);
            break;
        case 1011:
            x.protocol = 4;
            break;
        case 1015:
            x.timeout = va_arg(args, long);
            break;
        case 1016:
            errorsOnly = 1;
            break;
        case 1009:
            listMode = 0;
            break;
        default:
            return -7;
        case 1001:
            break;
        }
    }
    va_end(args);

    x.files = NewFileList(name, listMode);
    SendBatch(&x);
    if (!errorsOnly && !x.error) {
        return x.result;
    }
    return x.error;
}
