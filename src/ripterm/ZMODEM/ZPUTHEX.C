/* Format and send a hexadecimal header. */

#pragma option -a-

typedef struct {
    void *files;  /* Files */
    char *name;  /* Name string */
    long packets, position;  /* Packets, Position */
    long length;  /* Data length */
    long stamp;  /* Stamp */
    void *notify, *context;  /* Notify, Context */
    unsigned char *data;  /* Payload */
    void *file;  /* File reference */
    void *port;  /* Port reference */
    int escape, count, error, used;  /* Escape, Element count, Error code, Used */
    char status[4];  /* Operation status */
    int resume, timeout, total, failures;  /* Resume, Timeout limit, Running total, Failures */
    unsigned char flags, sending, stripPath;  /* Option bits, Sending, Strip path */
    int cans, garbage;  /* Cans, Garbage */
    int capabilities, block, limit, type;  /* Capabilities, Block, Upper bound, Type code */
    unsigned char header[4];  /* Header */
    int format, recover, throttle;  /* Format string, Recover, Throttle */
    char reserved[1];  /* Reserved */
} Transfer;


extern unsigned Crc16Char(unsigned, char);
extern unsigned Crc16Block(int, unsigned, void *);
extern int WriteTimed(Transfer *, void *, int);
extern char ZFmt02X[], ZFmt04X[], ZFmtC[];  /* Used together in ZPutHex */
#include <stdio.h>

/* Format and send a hexadecimal header. Uses Crc16Char and WriteTimed. */
int ZPutHex(Transfer *xfer, char type, unsigned char *header)
{
    char *p;
    char frame[22];  /* Frame */
    unsigned crc;  /* Result from Crc16Char */
    int count = 4;  /* Passed to Crc16Block */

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
