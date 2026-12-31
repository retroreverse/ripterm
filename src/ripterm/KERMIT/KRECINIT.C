/* Wait for the sender to announce its packet settings. */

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
extern char KTxtReceivedInitialSPa[];  /* Display text for KReceiveInit */
extern char KTxtTimeoutWaitingInit[];  /* Display text for KReceiveInit */
extern char KTxtFunnyPacket[];  /* Display text for KExchange */
extern char KTxtProtocolError[];  /* Display text for KReceiveData */
extern int far XferLog();
extern int far KInitAck();
extern int far KPutPacket(Transfer far *, char, int, char far *);
extern char far KGetPacket();
extern int far KRetry();
extern int far KSetParams();
extern int far KError();

/* Wait for the sender to announce its packet settings. Uses KGetPacket and KError. */
int far KReceiveInit(Transfer far *x)
{
    int type;  /* Result from KGetPacket */

    for (;;) {
        type = KGetPacket(x);
        switch (type) {
        case 'S':
            XferLog(x, KTxtReceivedInitialSPa);
            KSetParams(x);
            return KInitAck(x);
        case 'T':
            XferLog(x, KTxtTimeoutWaitingInit);
            if (!KRetry(x))
                return 0;
            if (!KPutPacket(x, 'N', 0, KEmpty))
                return 0;
            break;
        case 'Q':
            XferLog(x, KTxtFunnyPacket);
            if (!KRetry(x))
                return 0;
            if (!KPutPacket(x, 'N', 0, KEmpty))
                return 0;
            break;
        default:
            XferLog(x, KTxtProtocolError);
            x->error = -614;
            KError(x);
            return 0;
        }
    }
}
