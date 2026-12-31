/* Send the contents of a file. */

#include <stdio.h>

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


extern void XferLog(Transfer *, char *, ...);
extern char ZFmtSendfiledataZrposL[], ZTxtSendfileReceivedAn[];
extern char ZFmtSendfileFrameTypeD[];
extern char *AllocPort(int);
extern void FreePort(void *);
extern int ZPutBinary(Transfer *, char, char *);
extern int ZReadHeader(Transfer *, int);

void ZSendFrame(Transfer *xfer) { }

void ZSendFileData(Transfer *xfer)
{
    int i;
    char *header = 0;
    int done, type;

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
