/* Acknowledge incoming Kermit data and attribute packets. */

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

extern char KEmpty[];
extern char KTxtFunnyPacket[];
extern char KTxtProtocolError[];
extern char KTxtAbortedFromRemoteE[];
extern char KTxtReceivedDuplicateF[];
extern char KTxtClosingFile[];
extern char KTxtTimeoutWaitingData[];
extern char KTxtReceivedAnPacket[];
extern char KFmtReceivedBlockLd[];
extern char KTxtReceivedDuplicateD[];
extern int far XferLog();
extern int far CloseStamped();
extern int far KAck();
extern int far KRepeatAck();
extern int far KWriteData();
extern int far KPutPacket(Transfer far *, char, int, char far *);
extern char far KGetPacket();
extern int far KRetry();
extern int far KError();

int far KAttributes() { }

int far KReceiveData(Transfer far *x)
{
    int type;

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
