/* Open the current transfer file for reading or writing. */

#include <stdio.h>

#pragma option -a-

typedef struct {
    char head[12];  /* Queue head */
    char name[128];  /* Name string */
    long size;  /* Storage size */
} FileItem;

typedef struct {
    FileItem far *item;  /* Item */
    char far *name;  /* Name string */
    char pad1[4];  /* Layout padding */
    long offset;  /* Displacement */
    long size;  /* Storage size */
    char pad2[16];  /* Layout padding */
    FILE far *fp;  /* Open stream */
    char pad3[6];  /* Layout padding */
    int count;  /* Element count */
    int error;  /* Error code */
    char pad4[14];  /* Layout padding */
    char protocol;  /* Protocol */
    char sending;  /* Sending */
    char pad5[19];  /* Layout padding */
    int resume;  /* Resume */
} XferState;

#pragma option -a.

extern char XferFmtOpeningFileS[];  /* Format template for OpenXferFile */
extern char XferTxtRb[];  /* Display text for OpenXferFile */
extern char XferTxtAb[];  /* Display text for OpenXferFile */
extern char XferTxtWb[];  /* Display text for OpenXferFile */
extern char XferFmtResumingAtOffsetLd[];  /* Format template for OpenXferFile */
extern char XferTxtFailedOpenFile[];  /* Display text for OpenXferFile */
extern FILE far *(far *FileOpenHook)();
extern int far AbortXfer();

/* Local call target for BCC. The object joiner resolves XferLog in its own module. */
void far XferLog() {}
/* Local call target for BCC. The object joiner resolves EndXfer in its own module. */
void far EndXfer() {}

/* Open the current transfer file for reading or writing. Uses XferLog and EndXfer. */
int far OpenXferFile(XferState far *xf)
{
    xf->offset = 0L;
    if (xf->sending) {
        if (xf->item)
            xf->name = xf->item->name;
        XferLog(xf, XferFmtOpeningFileS, xf->name);
        xf->fp = (*FileOpenHook)(xf, xf->name, XferTxtRb);
    } else {
        XferLog(xf, XferFmtOpeningFileS, xf->name);
        if (xf->protocol == 7 && xf->resume) {
            xf->fp = (*FileOpenHook)(xf, xf->name, XferTxtAb);
            fseek(xf->fp, 0L, SEEK_END);
            if (ftell(xf->fp) > xf->size) {
                fclose(xf->fp);
                xf->fp = (*FileOpenHook)(xf, xf->name, XferTxtWb);
            } else {
                if ((xf->offset = ftell(xf->fp)) != 0)
                    XferLog(xf, XferFmtResumingAtOffsetLd, xf->offset);
            }
        } else {
            xf->fp = (*FileOpenHook)(xf, xf->name, XferTxtWb);
        }
    }
    if (xf->fp) {
        xf->count++;
        if (xf->sending && xf->item)
            xf->size = xf->item->size;
        if (AbortXfer(xf))
            return 0;
        return 1;
    }
    xf->error = -602;
    XferLog(xf, XferTxtFailedOpenFile);
    EndXfer(xf);
    return 0;
}
