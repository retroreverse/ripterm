/* Receive a file and acknowledge each completed block. */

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

extern char XyTxtEndFileCleaningUp[];  /* Display text for ReceiveBlocks */
extern int far StartXfer();
extern int far XferLog();
extern int far EndXfer();
extern int far OpenXferFile();
extern int far ReceiveBlock();
extern int far SendNak();
extern int far SendAck();

/* Receive a file and acknowledge each completed block. Uses StartXfer and EndXfer. */
void far ReceiveBlocks(Transfer far *x)
{
    int done;  /* Done */

    x->sending = 0;
    if (!StartXfer(x))
        return;
    x->block = 1;
    if (!OpenXferFile(x))
        return;
    if (!SendNak(x))
        return;
    done = 0;
    while (!done) {
        if (!ReceiveBlock(x))
            break;
        switch (x->type) {
        case 1:
        case 2:
            if (fwrite(x->data, x->length, 1, x->stream) != 1) {
                x->error = -607;
                goto finish;
            }
            x->position += x->length;
            if (x->protocol <= 2 && !SendAck(x))
                done = 1;
            x->retries = 0;
            break;
        case 4:
            SendAck(x);
            XferLog(x, XyTxtEndFileCleaningUp);
            done = 1;
            break;
        default:
            x->error = -611;
            done = 1;
        }
    }
finish:
    EndXfer(x);
}
