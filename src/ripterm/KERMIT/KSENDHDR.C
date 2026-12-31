/* Send the file name and optional date and size attributes. */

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

extern char KFmt04D02D02D02D02D02D[];  /* Format template for KSendHeader */
extern char KFmtPacketS[];  /* Format template for KSendHeader */
extern char KFmt010Ld[];  /* Format template for KSendHeader */
extern int far sprintf();
extern int far strlen();
extern int far XferLog();
extern char far * far BaseName();
extern int far KExchange(Transfer far *, char, int, char far *);

/* Send the file name and optional date and size attributes. Called by KSendFile. */
int far KSendHeader(Transfer far *x)
{
    int result;  /* Result from KExchange */
    char far *name = x->name;  /* Result from BaseName */
    char attr[40];  /* Passed to strlen */

    if (x->batch)
        name = BaseName(x->name);
    result = KExchange(x, 'F', strlen(name), name);
    if (!result)
        return result;
    if (!(x->capabilities & 8))
        return result;
    attr[0] = '#';
    attr[1] = '1';
    sprintf(attr + 2, KFmt04D02D02D02D02D02D, x->files->year,
            x->files->month, x->files->day, x->files->hour,
            x->files->minute, x->files->second);
    XferLog(x, KFmtPacketS, attr);
    attr[19] = '1';
    attr[20] = '*';
    sprintf(attr + 21, KFmt010Ld, x->size);
    return KExchange(x, 'A', strlen(attr), attr);
}
