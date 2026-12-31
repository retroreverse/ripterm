/* Send the file and retry unacknowledged blocks. */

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

extern char XyTxtFileTransmissionCo[];  /* Display text for SendBlocks */
extern char XyTxtExceededMaximumErr[];  /* Display text for SendBlocks */
extern int far StartXfer();
extern int far XferLog();
extern int far EndXfer();
extern int far OpenXferFile();
extern int far SendBlock();
extern int far AwaitStart();
extern int far LoadBlock();
extern int far AwaitAck();
extern int far SendEot();

/* Send the file and retry unacknowledged blocks. Uses StartXfer and AwaitAck. */
void far SendBlocks(Transfer far *x)
{
    int done, sent;  /* Done, Result from SendBlock */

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
