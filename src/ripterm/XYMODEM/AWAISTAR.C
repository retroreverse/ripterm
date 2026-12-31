/* Wait for the receiver to select a checking method. */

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

extern char XyTxtRemoteEndSentCance[];  /* Display text for AwaitStart */
extern char XyTxtFallingBackChecksu[];  /* Display text for AwaitStart */
extern int far XferLog();
extern int far AbortXfer();
extern int far GetTimed();

/* Wait for the receiver to select a checking method. Uses GetTimed and XferLog. */
int far AwaitStart(Transfer far *x)
{
    int ch;  /* Result from GetTimed */
    long timeout;  /* Timeout limit */
    int previous;  /* Previous */

    do {
        timeout = x->timeout;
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
                    XferLog(x, XyTxtRemoteEndSentCance);
                    return 0;
                }
                break;
            case 21:
                if (x->crc) {
                    XferLog(x, XyTxtFallingBackChecksu);
                    x->crc = 0;
                    return 1;
                } else {
                    return 1;
                }
            case 'C':
                if (x->crc && x->protocol < 3)
                    return 1;
                break;
            case 'G':
                if (x->protocol >= 3)
                    return 1;
                break;
            default:
                while (GetTimed(x->port, 1000L) >= 0) {
                    if (AbortXfer(x))
                        return 0;
                }
            }
        }
        x->errors++;
        if (++x->retries >= 10) {
            x->error = -608;
            return 0;
        }
    } while (1);
}
