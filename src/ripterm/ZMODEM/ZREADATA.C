/* Read a data subpacket and check its CRC. */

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


int ZReadChar(Transfer *xfer) { }
int ZReadCrc32(Transfer *xfer, int end) { }
int ZReadCrc16(Transfer *xfer, int end) { }

int ZReadData(Transfer *xfer)
{
    int ch, status;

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
