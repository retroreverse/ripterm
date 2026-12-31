/* Expand repeated characters and remove Kermit quoting. */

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

extern void far KError();

int far KWriteData(Transfer far *x)
{
    int i, high;
    unsigned char ch;
    int copies;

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
