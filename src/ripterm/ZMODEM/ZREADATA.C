/* Read a data subpacket and check its CRC. */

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


/* Local call target for BCC. The object joiner resolves ZReadChar in its own module. */
int ZReadChar(Transfer *xfer) { }
/* Local call target for BCC. The object joiner resolves ZReadCrc32 in its own module. */
int ZReadCrc32(Transfer *xfer, int end) { }
/* Local call target for BCC. The object joiner resolves ZReadCrc16 in its own module. */
int ZReadCrc16(Transfer *xfer, int end) { }

/* Read a data subpacket and check its CRC. Uses ZReadChar and ZReadCrc16. */
int ZReadData(Transfer *xfer)
{
    int ch, status;  /* Result from ZReadChar, Result from ZReadCrc32 */

    xfer->used = 0;
    for (;;) {
        ch = ZReadChar(xfer);
        if (ch < 0)
            return ch;
        if (ch < 256) {
            if (xfer->used >= 1024)
                return -31;
            xfer->data[xfer->used++] = ch;
        } else {
            switch (ch & 255) {
            case 'h': case 'i': case 'j': case 'k':
                if (xfer->format == 'C')
                    status = ZReadCrc32(xfer, ch);
                else
                    status = ZReadCrc16(xfer, ch);
                if (status < 0)
                    return status;
                return ch & 255;
            default:
                return -1;
            }
        }
    }
}
