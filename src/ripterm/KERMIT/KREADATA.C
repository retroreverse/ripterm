/* Quote file data and compress runs for a Kermit packet. */

#include <stdio.h>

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
    char far *input;
    FILE far *stream;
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

int far KReadData(Transfer far *x, char far *data)
{
    int used, ch, low;
    int mask, last, count, start;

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
