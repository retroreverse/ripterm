/* Send a binary frame header. */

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
extern unsigned long Crc32Char(unsigned long, char);
extern unsigned long Crc32Block(int, unsigned long, void *);
extern int WriteTimed(Transfer *, void *, int);
extern int ZQuote(char *, unsigned char);

/* Send a binary frame header. Uses Crc32Char and WriteTimed. */
int ZPutBinary(Transfer *xfer, char type, char *header)
{
    unsigned crc;  /* Result from Crc16Char */
    unsigned long crc32;  /* Result from Crc32Char */
    char frame[24];  /* Frame */
    int len, count = 4;  /* Data length, Passed to Crc32Block */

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
