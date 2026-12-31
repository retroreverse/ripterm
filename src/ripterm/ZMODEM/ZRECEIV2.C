/* Receive a batch of files. */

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
#include <stdio.h>
#include <string.h>

extern char ZHeader[], ZFmtStrippedFilenameS2[], ZFmtLdLo[];  /* Used together in ZReceive */
extern int StartXfer(Transfer *);
extern char *BaseName(char *);
extern int OpenXferFile(Transfer *);
extern void CloseStamped(Transfer *);
extern void EndXfer(Transfer *);

/* Local call target for BCC. The object joiner resolves ZReadFileData in its own module. */
void ZReadFileData(Transfer *xfer) { }
/* Local call target for BCC. The object joiner resolves ZGetFileName in its own module. */
int ZGetFileName(Transfer *xfer) { }

/* Receive a batch of files. Uses StartXfer and EndXfer. */
void ZReceive(Transfer *xfer)
{
    char name[144];  /* Result from BaseName */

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
