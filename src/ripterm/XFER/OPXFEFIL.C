/* Open the current transfer file for reading or writing. */

#include <stdio.h>

#pragma option -a-

typedef struct {
    char head[12];
    char name[128];
    long size;
} FileItem;

typedef struct {
    FileItem far *item;
    char far *name;
    char pad1[4];
    long offset;
    long size;
    char pad2[16];
    FILE far *fp;
    char pad3[6];
    int count;
    int error;
    char pad4[14];
    char protocol;
    char sending;
    char pad5[19];
    int resume;
} XferState;

#pragma option -a.

extern char XferFmtOpeningFileS[];
extern char XferTxtRb[];
extern char XferTxtAb[];
extern char XferTxtWb[];
extern char XferFmtResumingAtOffsetLd[];
extern char XferTxtFailedOpenFile[];
extern FILE far *(far *FileOpenHook)();
extern int far AbortXfer();

void far XferLog() {}
void far EndXfer() {}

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
