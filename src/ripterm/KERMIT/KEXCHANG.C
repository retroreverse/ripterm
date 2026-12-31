/* Transmit a packet and wait for its acknowledgement. */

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

extern char KTxtFunnyPacket[];
extern char KTxtAbortedFromRemoteE[];
extern char KTxtReceivedBadAckPack[];
extern char KTxtReceivedNakPacket[];
extern char KTxtTimedOutWaitingPac[];
extern int far XferLog();
extern int far KPutPacket(Transfer far *, char, int, char far *);
extern char far KGetPacket();
extern int far KRetry();
extern int far KError();

int far KExchange(Transfer far *x, char type, int length, char far *data)
{
    int reply;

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
