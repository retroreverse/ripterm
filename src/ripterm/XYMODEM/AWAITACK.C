/* Wait for a block acknowledgement or a remote cancel. */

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

int far AwaitAck(Transfer far *x)
{
    int ch;
    long timeout;
    int previous;

    if (x->protocol != 3 && x->protocol != 4) {
        if (x->port->error < 0)
            return 0;
        while (x->port->pending(x->port) > 0) {
            if (AbortXfer(x))
                return 0;
        }
        if (x->port->error == -24)
            x->port->error = 0;
    }
    if (x->length && (x->protocol == 3 || x->protocol == 4) &&
        x->port->available(x->port) <= 0)
        return 1;
    timeout = x->timeout;
    while ((ch = GetTimed(x->port, 1000L)) < 0) {
        if (AbortXfer(x))
            return 0;
        timeout -= 1000L;
        if (timeout <= 0)
            break;
    }
    if (timeout <= 0)
        return 0;
    {
        previous = x->type;
        x->type = ch;
        switch (ch) {
        case 24:
            if (x->protocol == 3 || x->protocol == 4)
                x->error = -606;
            if (previous == 24)
                x->error = -606;
            return 0;
            break;
        case 21:
            if (x->protocol == 3 || x->protocol == 4)
                x->error = -606;
            return 0;
            break;
        case 6:
            return 1;
        default:
            while (GetTimed(x->port, 1000L) >= 0) {
                if (AbortXfer(x))
                    break;
            }
        }
    }
    return 0;
}
