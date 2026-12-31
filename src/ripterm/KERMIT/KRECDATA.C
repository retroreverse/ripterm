/* Acknowledge incoming Kermit data and attribute packets. */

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

extern char KEmpty[];  /* K empty shared across routines */
extern char KTxtFunnyPacket[];  /* Display text for KExchange */
extern char KTxtProtocolError[];  /* Display text for KReceiveData */
extern char KTxtAbortedFromRemoteE[];  /* Display text for KExchange */
extern char KTxtReceivedDuplicateF[];  /* Display text for KReceiveData */
extern char KTxtClosingFile[];  /* Display text for KReceiveData */
extern char KTxtTimeoutWaitingData[];  /* Display text for KReceiveData */
extern char KTxtReceivedAnPacket[];  /* Display text for KReceiveData */
extern char KFmtReceivedBlockLd[];  /* Format template for KReceiveData */
extern char KTxtReceivedDuplicateD[];  /* Display text for KReceiveData */
extern int far XferLog();
extern int far CloseStamped();
extern int far KAck();
extern int far KRepeatAck();
extern int far KWriteData();
extern int far KPutPacket(Transfer far *, char, int, char far *);
extern char far KGetPacket();
extern int far KRetry();
extern int far KError();

/* Local call target for BCC. The object joiner resolves KAttributes in its own module. */
int far KAttributes() { }

/* Acknowledge incoming Kermit data and attribute packets. Uses KGetPacket and KWriteData. */
int far KReceiveData(Transfer far *x)
{
    int type;  /* Result from KGetPacket */

    for (;;) {
        type = KGetPacket(x);
        switch (type) {
        case 'F':
            XferLog(x, KTxtReceivedDuplicateF);
            if (!KRetry(x))
                return 0;
            if (!KRepeatAck(x))
                return 0;
            break;
        case 'Z':
            XferLog(x, KTxtClosingFile);
            CloseStamped(x);
            if (!KAck(x))
                return 0;
            return 1;
        case 'T':
            XferLog(x, KTxtTimeoutWaitingData);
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
        case 'A':
            XferLog(x, KTxtReceivedAnPacket);
            KAttributes(x);
            if (!KAck(x))
                return 0;
            break;
        case 'E':
            XferLog(x, KTxtAbortedFromRemoteE);
            x->error = -606;
            KError(x);
            return 0;
        case 'D':
            if (x->sequence == (x->packet & 63)) {
                XferLog(x, KFmtReceivedBlockLd, x->packet);
                if (!KWriteData(x) || !KAck(x))
                    return 0;
                x->retries = 0;
            } else {
                XferLog(x, KTxtReceivedDuplicateD);
                if (!KRepeatAck(x))
                    return 0;
            }
            break;
        default:
            XferLog(x, KTxtProtocolError);
            x->error = -614;
            KError(x);
            return 0;
        }
    }
}
