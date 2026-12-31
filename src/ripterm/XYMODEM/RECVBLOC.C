/* Receive a file and acknowledge each completed block. */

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

extern char XyTxtEndFileCleaningUp[];
extern int far StartXfer();
extern int far XferLog();
extern int far EndXfer();
extern int far OpenXferFile();
extern int far ReceiveBlock();
extern int far SendNak();
extern int far SendAck();

void far ReceiveBlocks(Transfer far *x)
{
    int done;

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
