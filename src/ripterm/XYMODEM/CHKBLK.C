/* Check the incoming block and request a retry on error. */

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

extern char XyFmtBadCrcOnBlockNumbe[];  /* Format template for CheckBlock */
extern char XyFmtBadChecksumOnBlock[];  /* Format template for CheckBlock */
extern int far XferLog();
extern int far Crc16Block();
extern int far SendNak();

/* Check the incoming block and request a retry on error. Uses Crc16Block and XferLog. */
int far CheckBlock(Transfer far *x)
{
    int i, sum;  /* Sum */

    if (x->crc) {
        if (Crc16Block(x->length, 0, x->data) != x->check) {
            if (!SendNak(x))
                return 0;
            x->errors++;
            x->retries++;
            XferLog(x, XyFmtBadCrcOnBlockNumbe, x->block);
            return 0;
        }
    } else {
        sum = 0;
        for (i = 0; x->length > i; i++)
            sum += x->data[i];
        if (x->check != (sum & 255)) {
            if (!SendNak(x))
                return 0;
            x->errors++;
            x->retries++;
            XferLog(x, XyFmtBadChecksumOnBlock, x->block);
            return 0;
        }
    }
    return 1;
}
