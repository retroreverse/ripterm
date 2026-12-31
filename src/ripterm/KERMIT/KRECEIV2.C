/* Receive the files in a Kermit group. */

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

extern int far StartXfer();
extern int far KReceiveInit();
extern int far KReceiveFile();
extern int far KReceiveData();

int far KReceive(Transfer far *x)
{
    x->sending = 0;
    if (!StartXfer(x))
        return 0;
    if (!KReceiveInit(x))
        return 0;
    for (;;) {
        if (!KReceiveFile(x))
            return 0;
        if (!KReceiveData(x))
            return 0;
    }
}
