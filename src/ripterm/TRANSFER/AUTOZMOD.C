/* Handle an automatic ZMODEM download request from the host. */

#include <stddef.h>

extern char far *TransferBuf;  /* Working buffer used by DrawButton */
extern void far *ComPort;  /* Com port shared across routines */
extern char RecoveryOff, TransferPending;  /* Used together in AutoZmodem */
extern char UploadList[];  /* Upload list shared across routines */
extern void far *UploadTail;  /* Upload tail shared across routines */
extern int XferMode, XferwinValue5;  /* Used together in AutoZmodem */
extern int ViewLeft, ViewTop, ViewRight, ViewBottom;  /* Used together in AutoZmodem */
extern char TransferTxtZModem[], TransferTxtDownload[];  /* Used together in AutoZmodem */
extern char TransferTxtDownloadWindow[], TransferTxtTransferBuffers[];  /* Used together in AutoZmodem */
extern void far *XferWindow;  /* Transfer window shared across routines */
extern int MaxY, MaxX;  /* Used together in AsciiStatus */
extern char far *far GetMemory();
extern void far XferStatus();
extern void far StartClock();
extern void far UpdateXfer();
extern void far OpenStream();
extern void far OpenUpload();
extern void far RingBell();
extern void far Trill();
extern int far TestCarrier();
extern void far SetFileOpen();
extern void far ListDelete();
extern void far ShowMouse();
extern void far HideMouse();
extern void far farfree();
extern void far CloseWindow();
extern void far LowMemory();
extern void far TransferError();
extern int far ZmodemReceive();
extern void far setviewport();

/* Local call target for BCC. The object joiner resolves RunExtension in its own module. */
void far RunExtension() {}
/* Local call target for BCC. The object joiner resolves TransferWindow in its own module. */
void far *far TransferWindow() {}
/* Local call target for BCC. The object joiner resolves Rubout in its own module. */
void far Rubout() {}

/* Handle an automatic ZMODEM download request from the host. Called by Terminal. */
void far AutoZmodem(void)
{
    char far *probe;  /* Result from GetMemory */
    int status;  /* Result from ZmodemReceive */

    *TransferBuf = 0;
    XferMode = 1;
    HideMouse();
    Rubout();
    Rubout();
    Rubout();
    Rubout();
    Rubout();
    XferwinValue5 = 1;
    if (ViewBottom != MaxY || ViewTop != 0 || ViewLeft != 0 ||
        ViewRight != MaxX) {
        setviewport(ViewLeft = 0, ViewTop = 0, ViewRight = MaxX,
                    ViewBottom = MaxY, 1);
    }
    if ((XferWindow = TransferWindow(TransferTxtZModem,
                                     TransferTxtDownload, 0, 1)) == NULL) {
        LowMemory(0L, TransferTxtDownloadWindow);
        return;
    }
    StartClock();
    if ((probe = GetMemory(1600)) == NULL) {
        LowMemory(0L, TransferTxtTransferBuffers);
        CloseWindow(XferWindow);
        XferWindow = NULL;
        ShowMouse();
        return;
    }
    farfree(probe);
    SetFileOpen(OpenUpload);
    HideMouse();
    if (RecoveryOff) {
        if (TestCarrier(ComPort) == 128) {
            if ((status = ZmodemReceive(ComPort, XferStatus, UpdateXfer,
                                        1007, 27, 1006, 1014, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
        } else {
            if ((status = ZmodemReceive(ComPort, XferStatus, UpdateXfer,
                                        1007, 27, 1014, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
        }
    } else {
        if (TestCarrier(ComPort) == 128) {
            if ((status = ZmodemReceive(ComPort, XferStatus, UpdateXfer,
                                        1007, 27, 1006, 1014, 1013, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
        } else {
            if ((status = ZmodemReceive(ComPort, XferStatus, UpdateXfer,
                                        1007, 27, 1014, 1013, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
        }
    }
    SetFileOpen(OpenStream);
    if (status < 0 && UploadTail)
        ListDelete(UploadList, UploadTail, 1);
    ShowMouse();
    TransferPending = 1;
    if (status >= 0)
        Trill();
    CloseWindow(XferWindow);
    RunExtension();
}
