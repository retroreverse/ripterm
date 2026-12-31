/* Read a YMODEM header and receive each file in turn. */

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

#include <string.h>

extern char XyFmtStrippedNameS[], XyFmtLdLo[], ReceiveBatchBuf[];
extern int (far *IdleHook)();
extern int far StartXfer(), SendNak(), ReceiveBlock(), SendAck();
extern void far XferLog(), EndXfer();
extern char far * far BaseName();
extern long far Millis();

void far ReceiveBlocks() { }

void far ReceiveBatch(Transfer far *x)
{
    int done = 0;
    long limit;
    Transfer header;

    header = *x;
    header.sending = 0;
    while (!done) {
        header.size = 0;
        if (!StartXfer(&header))
            break;
        header.block = 0;
        if (!SendNak(&header))
            break;
        if (!ReceiveBlock(&header))
            break;
        if (!SendAck(&header))
            break;
        if (header.type != 1 && header.type != 2)
            break;
        strcpy(ReceiveBatchBuf, header.data);
        x->name = ReceiveBatchBuf;
        if (!strlen(ReceiveBatchBuf)) {
stop:
            done = 1;
        } else {
            if (header.strip) {
                strcpy(ReceiveBatchBuf, BaseName(header.data));
                XferLog(&header, XyFmtStrippedNameS, ReceiveBatchBuf);
            }
            if (sscanf(header.data + strlen(header.data) + 1,
                       XyFmtLdLo, &x->size, &x->date) < 2)
                x->date = -1L;
            x->files = 0;
            ReceiveBlocks(x);
            limit = Millis() + 1000;
            while (Millis() < limit)
                IdleHook(x->port);
            if (x->error)
                goto stop;
        }
        EndXfer(&header);
    }
    EndXfer(&header);
    if (header.error)
        x->error = header.error;
}
