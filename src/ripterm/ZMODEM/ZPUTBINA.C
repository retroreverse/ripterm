/* Send a binary frame header. */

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
extern unsigned long Crc32Char(unsigned long, char);
extern unsigned long Crc32Block(int, unsigned long, void *);
extern int WriteTimed(Transfer *, void *, int);
extern int ZQuote(char *, unsigned char);

int ZPutBinary(Transfer *xfer, char type, char *header)
{
    unsigned crc;
    unsigned long crc32;
    char frame[24];
    int len, count = 4;

    frame[0] = '*';
    frame[1] = 24;
    if (xfer->capabilities & 32) {
        frame[2] = 'C';
        crc32 = Crc32Char(-1L, type);
        crc32 = Crc32Block(count, crc32, header);
        crc32 = ~crc32;
        crc = 0;
    } else {
        frame[2] = 'A';
        crc = Crc16Char(0, type);
        crc = Crc16Block(count, crc, header);
        crc32 = 0;
    }
    len = 3;
    len += ZQuote(frame + len, type);
    while (count-- > 0)
        len += ZQuote(frame + len, *header++);
    if (xfer->capabilities & 32) {
        len += ZQuote(frame + len, crc32 & 255);
        len += ZQuote(frame + len, crc32 >> 8);
        len += ZQuote(frame + len, crc32 >> 16);
        len += ZQuote(frame + len, crc32 >> 24);
    } else {
        len += ZQuote(frame + len, crc >> 8);
        len += ZQuote(frame + len, crc & 255);
    }
    return WriteTimed(xfer, frame, len);
}
