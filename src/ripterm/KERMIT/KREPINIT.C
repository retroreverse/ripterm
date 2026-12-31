/* Acknowledge a repeated initialization packet. */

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
    char state[4];  /* State */
    int retries;  /* Retries */
    char protocol, sending, batch;  /* Protocol, Sending, Batch */
    int limit, quoting, attributes;  /* Upper bound, Quoting, Attributes */
    char timeout, padding, pad, eol, control, requested;  /* Timeout limit, Padding, Layout padding, End of line, Control, Requested */
    char prefix, repeat, offered, repeatChar, capabilities;  /* Prefix, Repeat, Offered, Repeat character, Capabilities */
    char spare[6];  /* Spare */
} Transfer;
#pragma option -a.

extern int far WaitInput();
extern void far KError();

/* Local call target for BCC. The object joiner resolves KInitAck in its own module. */
int far KInitAck() { }

/* Acknowledge a repeated initialization packet. Uses WaitInput and KError. */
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
