/* Wait for a file header or the end of a Kermit group. */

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
extern char KTxtFunnyPacket[];  /* Display text for KExchange */
extern char KTxtProtocolError[];  /* Display text for KReceiveData */
extern char KTxtReceivedDuplicateS[];  /* Display text for KReceiveFile */
extern char KTxtReceivedDuplicateZ[];  /* Display text for KReceiveFile */
extern char KFmtStrippedNameS[];  /* Format template for KReceiveFile */
extern char KTxtReceivedBreakComma[];  /* Display text for KReceiveFile */
extern char KTxtTimeoutWaitingBOrF[];  /* Display text for KReceiveFile */
extern char KTxtAbortedFromRemoteE[];  /* Display text for KExchange */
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

/* Wait for a file header or the end of a Kermit group. Uses KGetPacket and KPutPacket. */
int far KReceiveFile(Transfer far *x)
{
    int type;  /* Result from KGetPacket */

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
