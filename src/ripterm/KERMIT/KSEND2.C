/* Send a Kermit file group and close the exchange. */

#pragma option -a-
typedef struct {
    int (far *next)();  /* Next callback */
    char info[144];  /* Info */
    int year, month, day, hour, minute, second;  /* Year, Month, Day, Hour, Minute, Second */
} FileList;

typedef struct {
    FileList far *files;  /* Files */
    char far *name;  /* Name string */
    long packet, position, size, date;  /* Packet, Position, Storage size, Date */
    void far *progress, far *notify;  /* Progress, Notify */
    char far *input, far *output;  /* Input buffer, Output buffer */
    void far *port;  /* Port reference */
    int escape, result, error, length, block, sequence;  /* Escape, Return value, Error code, Data length, Block, Sequence */
    int flags;  /* Option bits */
    char state[6];  /* State */
    char protocol, sending, batch;  /* Protocol, Sending, Batch */
    int limit, quoting, attributes;  /* Upper bound, Quoting, Attributes */
    char timeout, padding, pad, eol, control, requested;  /* Timeout limit, Padding, Layout padding, End of line, Control, Requested */
    char prefix, repeat, offered, repeatChar, capabilities;  /* Prefix, Repeat, Offered, Repeat character, Capabilities */
    char spare[6];  /* Spare */
} Transfer;
#pragma option -a.

extern char KEmpty[];  /* K empty shared across routines */
extern char KTxtSendingSInitPacket[];  /* Display text for KSend */
extern char KTxtNone[];  /* Display text for KSend */
extern int far StartXfer();
extern int far XferLog();
extern int far AbortXfer();
extern int far KSendFile();
extern int far KExchange(Transfer far *, char, int, char far *);
extern int far KInitParams();
extern int far KSetParams();
extern int far KError();

/* Send a Kermit file group and close the exchange. Uses StartXfer and KError. */
int far KSend(Transfer far *x)
{
    char params[10];  /* Parameters */
    int length, more, result;  /* Result from KInitParams, More, Result from KExchange */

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
