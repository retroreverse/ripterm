/* Acknowledge a repeated initialization packet. */

#pragma option -a-
typedef struct {
    int (far *next)();
    char info[144];
    int year, month, day, hour, minute, second;
} FileList;

typedef struct {
    FileList far *files;
    char far *name;
    long packet, position, size, date;
    void far *progress, far *notify;
    char far *input, far *output;
    void far *port;
    int escape, result, error, length, block, sequence;
    int flags;
    char state[4];
    int retries;
    char protocol, sending, batch;
    int limit, quoting, attributes;
    char timeout, padding, pad, eol, control, requested;
    char prefix, repeat, offered, repeatChar, capabilities;
    char spare[6];
} Transfer;
#pragma option -a.

extern int far WaitInput();
extern void far KError();

int far KInitAck() { }

int far KRepeatInit(Transfer far *x)
{
    if (!WaitInput(x))
        return 0;
    --x->packet;
    if (x->sequence == (x->packet & 63)) {
        if (!KInitAck(x))
            return 0;
    } else {
        x->error = -614;
        KError(x);
        return 0;
    }
    return 1;
}
