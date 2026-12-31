/* Wait for the receiver to select a checking method. */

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

extern char XyTxtRemoteEndSentCance[];
extern char XyTxtFallingBackChecksu[];
extern int far XferLog();
extern int far AbortXfer();
extern int far GetTimed();

int far AwaitStart(Transfer far *x)
{
    int ch;
    long timeout;
    int previous;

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
