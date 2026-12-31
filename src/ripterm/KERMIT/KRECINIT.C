/* Wait for the sender to announce its packet settings. */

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
extern char KTxtReceivedInitialSPa[];
extern char KTxtTimeoutWaitingInit[];
extern char KTxtFunnyPacket[];
extern char KTxtProtocolError[];
extern int far XferLog();
extern int far KInitAck();
extern int far KPutPacket(Transfer far *, char, int, char far *);
extern char far KGetPacket();
extern int far KRetry();
extern int far KSetParams();
extern int far KError();

int far KReceiveInit(Transfer far *x)
{
    int type;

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
