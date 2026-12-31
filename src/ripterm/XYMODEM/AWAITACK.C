/* Wait for a block acknowledgement or a remote cancel. */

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

extern int far AbortXfer();
extern int far GetTimed();

/* Wait for a block acknowledgement or a remote cancel. Calls AbortXfer and GetTimed. */
int far AwaitAck(Transfer far *x)
{
    int ch;  /* Result from GetTimed */
    long timeout;  /* Timeout limit */
    int previous;  /* Previous */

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
