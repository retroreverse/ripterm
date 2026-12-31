/* Read the date and time from a file attribute packet. */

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

extern char KFmt9S9S[];  /* Format template for KParseDate */
extern char KParseDateData[];  /* Referenced by KParseDate */
extern char KTxt00[];  /* Display text for KParseDate */
extern char KFmt4D2D2D[];  /* Format template for KParseDate */
extern char KFmt2D2D2D[];  /* Format template for KParseDate */
extern int far memmove();
extern int far sscanf();
extern int far strcat();
extern int far strcpy();
extern int far strlen();
extern long far PackDate();

/* Read the date and time from a file attribute packet. Calls PackDate. */
void far KParseDate(Transfer far *x, char far *stamp)
{
    char date[10], time[10];  /* Result from PackDate, Passed to strcpy */
    int year = 0, month = 0, day = 0;  /* Passed to PackDate */
    int hour = 0, minute = 0, second = 0;  /* Hour */
    int fields;  /* Result from sscanf */

    fields = sscanf(stamp, KFmt9S9S, date, time);
    if (fields) {
        if (fields == 1)
            strcpy(time, KParseDateData);
        if (strlen(date) == 6) {
            memmove(date + 2, date, 7);
            if (date[2] >= '5') {
                date[0] = '1';
                date[1] = '9';
            } else {
                date[0] = '2';
                date[1] = '0';
            }
        }
        if (sscanf(date, KFmt4D2D2D, &year, &month, &day) == 3) {
            if (strlen(time) == 5)
                strcat(time, KTxt00);
            if (sscanf(time, KFmt2D2D2D, &hour, &minute, &second) == 3)
                x->date = PackDate(year, month, day, hour, minute, second);
        }
    }
}
