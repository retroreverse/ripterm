/* Receive and validate one block, trimming the final record. */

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

extern char XyFmtReadDByteBlockLd[];  /* Format template for ReceiveBlock */
extern int far XferLog();
extern int far AbortXfer();
extern int far CheckBlockNo();
extern int far CheckBlock();
extern int far ReadCheck();
extern int far ReadBlockData();
extern int far ReadBlockNo();
extern int far ReadBlockType();

/* Receive and validate one block, trimming the final record. Called by ReceiveBatch and
   ReceiveBlocks. */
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
