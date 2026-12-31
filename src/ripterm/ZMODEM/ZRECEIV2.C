/* Receive a batch of files. */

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
#include <stdio.h>
#include <string.h>

extern char ZHeader[], ZFmtStrippedFilenameS2[], ZFmtLdLo[];
extern int StartXfer(Transfer *);
extern char *BaseName(char *);
extern int OpenXferFile(Transfer *);
extern void CloseStamped(Transfer *);
extern void EndXfer(Transfer *);

void ZReadFileData(Transfer *xfer) { }
int ZGetFileName(Transfer *xfer) { }

void ZReceive(Transfer *xfer)
{
    char name[144];

    xfer->sending = 0;
    if (!StartXfer(xfer))
        return;
    while (ZGetFileName(xfer)) {
        strcpy(name, xfer->data);
        xfer->name = name;
        if (xfer->stripPath) {
            xfer->name = BaseName(name);
            XferLog(xfer, ZFmtStrippedFilenameS2, xfer->name);
        }
        if (sscanf(xfer->data + strlen(xfer->data) + 1,
                   ZFmtLdLo, &xfer->length, &xfer->stamp) < 2)
            xfer->stamp = -1;
        if (!OpenXferFile(xfer))
            break;
        ZReadFileData(xfer);
        if (xfer->error < 0)
            break;
        CloseStamped(xfer);
        xfer->name = ZHeader;
    }
    EndXfer(xfer);
}
