/* Read a block marker and allow for a slow start. */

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

extern int far AbortXfer();
extern int far GetTimed();
extern int far SendNak();

int far ReadBlockType(Transfer far *x)
{
    int ch;
    long timeout;
    int previous;

    if (x->block < 2)
        timeout = 5000L;
    else
        timeout = 10000L;
    while ((ch = GetTimed(x->port, 1000L)) < 0) {
        if (AbortXfer(x))
            return 0;
        timeout -= 1000L;
        if (timeout <= 0)
            break;
    }
    if (timeout > 0) {
        previous = x->type;
        x->type = ch;
        switch (ch) {
        case 24:
            if (previous == 24) {
                x->error = -606;
                return 0;
            }
            break;
        case 4:
            return 1;
        case 1:
            return 1;
        case 2:
            return 1;
        default:
            while (GetTimed(x->port, 1000L) >= 0) {
                if (AbortXfer(x))
                    return 0;
            }
        }
    }
    x->errors++;
    x->retries++;
    if (x->retries > 2 && x->block == 1 && x->protocol <= 2)
        x->crc = 0;
    SendNak(x);
    if (x->retries >= 10)
        x->error = -608;
    return 0;
}
