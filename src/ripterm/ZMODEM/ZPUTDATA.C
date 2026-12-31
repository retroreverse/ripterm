/* Send a data subpacket and its CRC. */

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
extern int PutTimed(Transfer *, int);
extern int ZPutChar(Transfer *, char);
extern void XferLog(Transfer *, char *, ...);
extern char ZTxtErrorSendingEncode[], ZTxtErrorSendingZdle[];
extern char ZTxtErrorSendingTermin[], ZTxtErrorSendingCrc32[];
extern char ZTxtErrorSendingCrc16[];

int ZPutData(Transfer *xfer, int count, char end)
{
    unsigned crc;
    unsigned long crc32;
    int status, i;

    if (xfer->capabilities & 32) {
        crc32 = Crc32Block(count, -1L, xfer->data);
        crc32 = Crc32Char(crc32, end);
        crc32 = ~crc32;
        crc = 0;
    } else {
        crc = Crc16Block(count, 0, xfer->data);
        crc = Crc16Char(crc, end);
        crc32 = 0;
    }
    for (i = 0; i < count; i++) {
        status = ZPutChar(xfer, xfer->data[i]);
        if (status < 0) {
            XferLog(xfer, ZTxtErrorSendingEncode);
            return status;
        }
    }
    status = PutTimed(xfer, 24);
    if (status < 0) {
        XferLog(xfer, ZTxtErrorSendingZdle);
        return status;
    }
    status = ZPutChar(xfer, end);
    if (status < 0) {
        XferLog(xfer, ZTxtErrorSendingTermin);
        return status;
    }
    if (xfer->capabilities & 32) {
        for (i = 0; i < 4; i++) {
            status = ZPutChar(xfer, (char)crc32);
            crc32 >>= 8;
            if (status < 0) {
                XferLog(xfer, ZTxtErrorSendingCrc32);
                return status;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            status = ZPutChar(xfer, crc >> 8);
            crc <<= 8;
            if (status < 0) {
                XferLog(xfer, ZTxtErrorSendingCrc16);
                return status;
            }
        }
    }
    if (end == 'k')
        return PutTimed(xfer, 17);
    return 0;
}
