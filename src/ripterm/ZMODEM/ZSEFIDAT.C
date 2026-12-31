/* Send the contents of a file. */

#include <stdio.h>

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


extern void XferLog(Transfer *, char *, ...);
extern char ZFmtSendfiledataZrposL[], ZTxtSendfileReceivedAn[];  /* Used together in ZSendFileData */
extern char ZFmtSendfileFrameTypeD[];  /* Format template for ZSendFileData */
extern char *AllocPort(int);
extern void FreePort(void *);
extern int ZPutBinary(Transfer *, char, char *);
extern int ZReadHeader(Transfer *, int);

/* Local call target for BCC. The object joiner resolves ZSendFrame in its own module. */
void ZSendFrame(Transfer *xfer) { }

/* Send the contents of a file. Uses AllocPort and ZPutBinary. */
void ZSendFileData(Transfer *xfer)
{
    int i;
    char *header = 0;  /* Result from AllocPort */
    int done, type;  /* Done, Result from ZReadHeader */

    header = AllocPort(4);
    if (!header)
        return;
    do {
        if (xfer->position == xfer->length)
            break;
        ZSendFrame(xfer);
        if (xfer->error < 0) {
            if (header)
                FreePort(header);
            return;
        }
        done = 0;
        while (!done) {
            type = ZReadHeader(xfer, 0);
            switch (type) {
            case 9:
                xfer->position = ((long)xfer->header[3] << 24)
                               + ((long)xfer->header[2] << 16)
                               + ((long)xfer->header[1] << 8)
                               + (unsigned)xfer->header[0];
                fseek(xfer->file, xfer->position, SEEK_SET);
                XferLog(xfer, ZFmtSendfiledataZrposL, xfer->position);
                xfer->block = 1;
                done = 1;
                break;
            case 3:
                XferLog(xfer, ZTxtSendfileReceivedAn);
                xfer->failures = 0;
                xfer->block = 0;
                done = 1;
                break;
            case 1: case 5:
                xfer->error = -606;
                done = 1;
                break;
            default:
                XferLog(xfer, ZFmtSendfileFrameTypeD, type);
                if (xfer->error < 0) {
                    if (header)
                        FreePort(header);
                    return;
                }
            }
        }
    } while (xfer->position < xfer->length);
    for (i = 0; i < 4; i++)
        header[i] = (xfer->position >> (i * 8)) & 255;
    ZPutBinary(xfer, 11, header);
    ZReadHeader(xfer, 0);
    if (header)
        FreePort(header);
    return;
}
