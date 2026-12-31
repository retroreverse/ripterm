/* Read a block marker and allow for a slow start. */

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
extern int far SendNak();

/* Read a block marker and allow for a slow start. Uses GetTimed and SendNak. */
int far ReadBlockType(Transfer far *x)
{
    int ch;  /* Result from GetTimed */
    long timeout;  /* Timeout limit */
    int previous;  /* Previous */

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
