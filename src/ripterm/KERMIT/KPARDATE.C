/* Read the date and time from a file attribute packet. */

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

extern char KFmt9S9S[];
extern char KParseDateData[];
extern char KTxt00[];
extern char KFmt4D2D2D[];
extern char KFmt2D2D2D[];
extern int far memmove();
extern int far sscanf();
extern int far strcat();
extern int far strcpy();
extern int far strlen();
extern long far PackDate();

void far KParseDate(Transfer far *x, char far *stamp)
{
    char date[10], time[10];
    int year = 0, month = 0, day = 0;
    int hour = 0, minute = 0, second = 0;
    int fields;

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
