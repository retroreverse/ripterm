/* Send the file name and optional date and size attributes. */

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

extern char KFmt04D02D02D02D02D02D[];
extern char KFmtPacketS[];
extern char KFmt010Ld[];
extern int far sprintf();
extern int far strlen();
extern int far XferLog();
extern char far * far BaseName();
extern int far KExchange(Transfer far *, char, int, char far *);

int far KSendHeader(Transfer far *x)
{
    int result;
    char far *name = x->name;
    char attr[40];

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
