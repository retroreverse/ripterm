/* Expand repeated characters and remove Kermit quoting. */

#include <stdio.h>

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
    char far *input;  /* Input buffer */
    FILE far *stream;  /* Stream */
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

extern void far KError();

/* Expand repeated characters and remove Kermit quoting. Calls KError. */
int far KWriteData(Transfer far *x)
{
    int i, high;  /* High */
    unsigned char ch;  /* Passed to putc */
    int copies;  /* Copies */

    i = 0;
    while (x->length > i) {
        ch = x->input[i + 4];
        i++;
        copies = 1;
        if (x->repeat && x->offered == ch) {
            copies = x->input[i + 4] - 32;
            i++;
            ch = x->input[i + 4];
            i++;
        }
        high = 0;
        if (x->quoting && x->requested == ch) {
            ch = x->input[i + 4];
            i++;
            high = 128;
        }
        if (x->control == ch) {
            ch = x->input[i + 4];
            i++;
            if ((ch & 127) > 62 && (ch & 127) < 96)
                ch = ch ^ 64;
        }
        ch |= high;
        if (x->attributes)
            ch &= 127;
        do {
            if ((unsigned char)putc(ch, x->stream) != ch) {
                x->error = -607;
                KError(x);
                return 0;
            }
            x->position++;
        } while (--copies > 0);
    }
    return 1;
}
