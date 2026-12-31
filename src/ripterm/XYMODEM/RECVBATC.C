/* Read a YMODEM header and receive each file in turn. */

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

#include <string.h>

extern char XyFmtStrippedNameS[], XyFmtLdLo[], ReceiveBatchBuf[];  /* Used together in ReceiveBatch */
extern int (far *IdleHook)();  /* Idle hook shared across routines */
extern int far StartXfer(), SendNak(), ReceiveBlock(), SendAck();
extern void far XferLog(), EndXfer();
extern char far * far BaseName();
extern long far Millis();

/* Local call target for BCC. The object joiner resolves ReceiveBlocks in its own module. */
void far ReceiveBlocks() { }

/* Read a YMODEM header and receive each file in turn. Uses StartXfer and EndXfer. */
void far ReceiveBatch(Transfer far *x)
{
    int done = 0;  /* Done */
    long limit;  /* Result from Millis */
    Transfer header;  /* Passed to StartXfer */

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
