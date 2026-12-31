/* Send the file and retry unacknowledged blocks. */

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

extern char XyTxtFileTransmissionCo[];
extern char XyTxtExceededMaximumErr[];
extern int far StartXfer();
extern int far XferLog();
extern int far EndXfer();
extern int far OpenXferFile();
extern int far SendBlock();
extern int far AwaitStart();
extern int far LoadBlock();
extern int far AwaitAck();
extern int far SendEot();

void far SendBlocks(Transfer far *x)
{
    int done, sent;

    x->sending = 1;
    x->date = -1L;
    if (!StartXfer(x))
        return;
    x->block = 1;
    if (x->files && !x->files->next(x->files)) {
        EndXfer(x);
        x->error = -619;
        return;
    }
    if (!OpenXferFile(x))
        return;
    if (!AwaitStart(x))
        goto finish;
    if (!LoadBlock(x)) {
        x->error = -607;
        goto finish;
    }
    done = 0;
    while (!done) {
        if (x->length) {
            sent = SendBlock(x);
        } else {
            XferLog(x, XyTxtFileTransmissionCo);
            sent = SendEot(x);
        }
        if (!sent)
            break;
        if (AwaitAck(x)) {
            x->retries = 0;
            if (!x->length)
                done = 1;
            else
                LoadBlock(x);
        } else if (!x->error) {
            x->errors++;
            if (++x->retries >= 10) {
                XferLog(x, XyTxtExceededMaximumErr);
                x->error = -610;
                done = 1;
            }
        } else {
            done = 1;
        }
    }
finish:
    EndXfer(x);
}
