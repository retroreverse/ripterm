/* Format and send a hexadecimal header. */

#pragma option -a-

typedef struct {
    void *files;
    char *name;
    long packets, position;
    long length;
    long stamp;
    void *notify, *context;
    unsigned char *data;
    void *file;
    void *port;
    int escape, count, error, used;
    char status[4];
    int resume, timeout, total, failures;
    unsigned char flags, sending, stripPath;
    int cans, garbage;
    int capabilities, block, limit, type;
    unsigned char header[4];
    int format, recover, throttle;
    char reserved[1];
} Transfer;


extern unsigned Crc16Char(unsigned, char);
extern unsigned Crc16Block(int, unsigned, void *);
extern int WriteTimed(Transfer *, void *, int);
extern char ZFmt02X[], ZFmt04X[], ZFmtC[];
#include <stdio.h>

int ZPutHex(Transfer *xfer, char type, unsigned char *header)
{
    char *p;
    char frame[22];
    unsigned crc;
    int count = 4;

    crc = Crc16Char(0, type);
    crc = Crc16Block(count, crc, header);
    frame[0] = '*';
    frame[1] = '*';
    frame[2] = 24;
    frame[3] = 'B';
    sprintf(frame + 4, ZFmt02X, type);
    p = frame + 6;
    while (count-- > 0) {
        sprintf(p, ZFmt02X, *header++);
        p += 2;
    }
    sprintf(p, ZFmt04X, crc);
    p += 6;
    if (type != 8 && type != 3) {
        sprintf(p, ZFmtC, 17);
        p++;
    }
    *p = 0;
    return WriteTimed(xfer, frame, p - frame);
}
