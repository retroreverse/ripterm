/* Negotiate packet limits, padding and quoting. */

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

/* Negotiate packet limits, padding and quoting. Called by KReceiveInit and KSend. */
void far KSetParams(Transfer far *x)
{
    if (x->length > 0)
        x->limit = x->input[4] - 32;
    if (x->length > 1)
        x->timeout = x->input[5] - 32;
    if (x->length > 2)
        x->padding = x->input[6] - 32;
    if (x->length > 3)
        x->pad = x->input[7] ^ 64;
    if (x->length > 4)
        x->eol = x->input[8] - 32;
    if (x->length > 5)
        x->control = x->input[9];
    if (x->length > 6)
        x->requested = x->input[10];
    if (x->length > 9)
        x->capabilities = x->input[13] - 32;
    if (x->length > 8) {
        x->offered = x->input[12];
        if (x->repeat == -1) {
            x->repeatChar = x->offered;
            if ((x->offered > 32 && x->offered < 63) ||
                (x->offered > 95 && x->offered < 127))
                x->repeat = 1;
            else
                x->repeat = 0;
        } else if (x->repeat == 1 && x->repeatChar != x->offered) {
            x->repeat = 0;
        }
    } else {
        x->repeat = 0;
    }
    if (x->prefix == 'Y' && x->requested != 'N' && x->requested != 'Y') {
        x->quoting = 1;
        x->prefix = x->requested;
    }
    if (x->prefix == '&' && (x->requested == '&' || x->requested == 'Y'))
        x->quoting = 1;
}
