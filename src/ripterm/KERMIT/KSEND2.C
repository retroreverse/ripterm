/* Send a Kermit file group and close the exchange. */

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
    char state[6];
    char protocol, sending, batch;
    int limit, quoting, attributes;
    char timeout, padding, pad, eol, control, requested;
    char prefix, repeat, offered, repeatChar, capabilities;
    char spare[6];
} Transfer;
#pragma option -a.

extern char KEmpty[];
extern char KTxtSendingSInitPacket[];
extern char KTxtNone[];
extern int far StartXfer();
extern int far XferLog();
extern int far AbortXfer();
extern int far KSendFile();
extern int far KExchange(Transfer far *, char, int, char far *);
extern int far KInitParams();
extern int far KSetParams();
extern int far KError();

int far KSend(Transfer far *x)
{
    char params[10];
    int length, more, result;

    x->sending = 1;
    x->date = -1L;
    if (!StartXfer(x))
        return 0;
    XferLog(x, KTxtSendingSInitPacket);
    x->name = KTxtNone;
    length = KInitParams(x, params);
    if (!KExchange(x, 'S', length, params))
        return 0;
    KSetParams(x);
    for (;;) {
        more = x->files->next(x->files);
        if (!more) {
            if (!x->result)
                x->error = -619;
            break;
        }
        x->position = 0;
        if (AbortXfer(x))
            return 0;
        if (!KSendFile(x))
            return 0;
    }
    result = KExchange(x, 'B', 0, KEmpty);
    KError(x);
    return result;
}
