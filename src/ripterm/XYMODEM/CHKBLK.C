/* Check the incoming block and request a retry on error. */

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

extern char XyFmtBadCrcOnBlockNumbe[];
extern char XyFmtBadChecksumOnBlock[];
extern int far XferLog();
extern int far Crc16Block();
extern int far SendNak();

int far CheckBlock(Transfer far *x)
{
    int i, sum;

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
