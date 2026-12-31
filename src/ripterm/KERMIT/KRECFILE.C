/* Wait for a file header or the end of a Kermit group. */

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
extern char KTxtFunnyPacket[];
extern char KTxtProtocolError[];
extern char KTxtReceivedDuplicateS[];
extern char KTxtReceivedDuplicateZ[];
extern char KFmtStrippedNameS[];
extern char KTxtReceivedBreakComma[];
extern char KTxtTimeoutWaitingBOrF[];
extern char KTxtAbortedFromRemoteE[];
extern int far strcpy();
extern int far XferLog();
extern int far OpenXferFile();
extern char far * far BaseName();
extern int far KAck();
extern int far KRepeatAck();
extern int far KRepeatInit();
extern int far KPutPacket(Transfer far *, char, int, char far *);
extern char far KGetPacket();
extern int far KRetry();
extern int far KError();

int far KReceiveFile(Transfer far *x)
{
    int type;

    for (;;) {
        type = KGetPacket(x);
        switch (type) {
        case 'S':
            XferLog(x, KTxtReceivedDuplicateS);
            if (!KRetry(x))
                return 0;
            if (!KRepeatInit(x))
                return 0;
            break;
        case 'Z':
            XferLog(x, KTxtReceivedDuplicateZ);
            if (!KRetry(x))
                return 0;
            if (!KRepeatAck(x))
                return 0;
            break;
        case 'F':
            strcpy(x->name, x->input + 4);
            if (x->batch) {
                strcpy(x->name, BaseName(x->input + 4));
                XferLog(x, KFmtStrippedNameS, x->name);
            }
            x->date = -1L;
            if (!OpenXferFile(x) || !KAck(x))
                return 0;
            return 1;
        case 'B':
            XferLog(x, KTxtReceivedBreakComma);
            KAck(x);
            KError(x);
            return 0;
        case 'T':
            XferLog(x, KTxtTimeoutWaitingBOrF);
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
            return 0;
        case 'E':
            XferLog(x, KTxtAbortedFromRemoteE);
            x->error = -606;
            KError(x);
            return 0;
        default:
            XferLog(x, KTxtProtocolError);
            x->error = -614;
            KError(x);
            return 0;
        }
    }
}
