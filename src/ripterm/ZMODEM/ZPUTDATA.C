/* Send a data subpacket and its CRC. */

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
extern int PutTimed(Transfer *, int);
extern int ZPutChar(Transfer *, char);
extern void XferLog(Transfer *, char *, ...);
extern char ZTxtErrorSendingEncode[], ZTxtErrorSendingZdle[];  /* Used together in ZPutData */
extern char ZTxtErrorSendingTermin[], ZTxtErrorSendingCrc32[];  /* Used together in ZPutData */
extern char ZTxtErrorSendingCrc16[];  /* Display text for ZPutData */

/* Send a data subpacket and its CRC. Uses Crc32Block and PutTimed. */
int ZPutData(Transfer *xfer, int count, char end)
{
    unsigned crc;  /* Result from Crc16Block */
    unsigned long crc32;  /* Result from Crc32Block */
    int status, i;  /* Result from ZPutChar */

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
