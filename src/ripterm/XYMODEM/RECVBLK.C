/* Receive and validate one block, trimming the final record. */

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

extern char XyFmtReadDByteBlockLd[];
extern int far XferLog();
extern int far AbortXfer();
extern int far CheckBlockNo();
extern int far CheckBlock();
extern int far ReadCheck();
extern int far ReadBlockData();
extern int far ReadBlockNo();
extern int far ReadBlockType();

int far ReceiveBlock(Transfer far *x)
{
    while (x->retries < 10) {
        if (AbortXfer(x))
            return 0;
        if (!ReadBlockType(x)) {
            if (!x->error)
                continue;
            return 0;
        }
        switch (x->type) {
        case 4:
            return 1;
        case 2:
            x->length = 1024;
            break;
        case 1:
            x->length = 128;
            break;
        default:
            x->error = -611;
            return 0;
        }
        if (!ReadBlockNo(x)) {
            if (!x->error)
                continue;
            return 0;
        }
        if (!ReadBlockData(x)) {
            if (!x->error)
                continue;
            return 0;
        }
        if (!ReadCheck(x)) {
            if (!x->error)
                continue;
            return 0;
        }
        if (!CheckBlockNo(x)) {
            if (!x->error)
                continue;
            return 0;
        }
        if (!CheckBlock(x)) {
            if (!x->error)
                continue;
            return 0;
        }
        XferLog(x, XyFmtReadDByteBlockLd, x->length, x->block);
        x->block++;
        if ((x->protocol == 2 || x->protocol == 4) && x->size > 0) {
            if (x->position + x->length > x->size)
                x->length = x->size - x->position;
        }
        return 1;
    }
    x->error = -610;
    return 0;
}
