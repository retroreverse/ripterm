/* Quote file data and compress runs for a Kermit packet. */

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

/* Quote file data and compress runs for a Kermit packet. Calls getc. */
int far KReadData(Transfer far *x, char far *data)
{
    int used, ch, low;  /* Value returned to the caller, Result from getc, Low */
    int mask, last, count, start;  /* Bit selection mask, Last, Element count, Starting position */

    if (x->attributes)
        mask = 127;
    else
        mask = 255;
    used = 0;
    last = -2;
    count = -1;
    start = -1;
    while (x->limit - 6 > used) {
        ch = getc(x->stream);
        if (x->repeat) {
            if (ch != last) {
                last = ch;
                count = 0;
                start = used;
            } else if (++count > 1) {
                while (count < 94) {
                    ch = getc(x->stream);
                    x->position++;
                    count++;
                    if (ch != last)
                        break;
                }
                low = (used - start) / 2;
                while (low-- > 0)
                    data[start + low + 2] = data[start + low];
                data[start] = x->repeatChar;
                data[start + 1] = count + 32;
                last = ch;
                count = 0;
                low = (used - start) / 2;
                start = start + low + 2;
                used = start;
            }
        }
        if (ch == EOF)
            break;
        x->position++;
        low = ch & 127;
        ch &= mask;
        if ((ch & 128) && x->quoting) {
            data[used++] = x->prefix;
            ch = low;
        }
        if (low < 32 || low == 127) {
            data[used++] = '#';
            ch = (unsigned char)(ch ^ 64);
        } else if (low == '#' || (x->quoting && x->prefix == low) ||
                   (x->repeat && x->repeatChar == ch)) {
            data[used++] = '#';
        }
        data[used++] = ch;
    }
    return used;
}
