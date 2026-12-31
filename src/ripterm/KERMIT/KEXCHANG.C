/* Transmit a packet and wait for its acknowledgement. */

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

extern char KTxtFunnyPacket[];  /* Display text for KExchange */
extern char KTxtAbortedFromRemoteE[];  /* Display text for KExchange */
extern char KTxtReceivedBadAckPack[];  /* Display text for KExchange */
extern char KTxtReceivedNakPacket[];  /* Display text for KExchange */
extern char KTxtTimedOutWaitingPac[];  /* Display text for KExchange */
extern int far XferLog();
extern int far KPutPacket(Transfer far *, char, int, char far *);
extern char far KGetPacket();
extern int far KRetry();
extern int far KError();

/* Transmit a packet and wait for its acknowledgement. Uses KPutPacket and KError. */
int far KExchange(Transfer far *x, char type, int length, char far *data)
{
    int reply;  /* Result from KGetPacket */

    for (;;) {
        if (!KPutPacket(x, type, length, data))
            return 0;
        reply = KGetPacket(x);
        switch (reply) {
        case 'Y':
            if (x->sequence == (x->packet & 63)) {
                x->packet++;
                return 1;
            }
            XferLog(x, KTxtReceivedBadAckPack);
            if (!KRetry(x))
                return 0;
            break;
        case 'N':
            XferLog(x, KTxtReceivedNakPacket);
            if (!KRetry(x))
                return 0;
            break;
        case 'A':
            return 0;
        case 'T':
            XferLog(x, KTxtTimedOutWaitingPac);
            if (!KRetry(x))
                return 0;
            break;
        case 'E':
            XferLog(x, KTxtAbortedFromRemoteE);
            x->error = -606;
            KError(x);
            return 0;
        default:
            XferLog(x, KTxtFunnyPacket);
            if (!KRetry(x))
                return 0;
        }
    }
}
