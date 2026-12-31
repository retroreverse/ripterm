/* Prompt for a download protocol and receive files from the host. */

#include <string.h>

extern char far *TransferBuf;  /* Working buffer used by DrawButton */
extern void far *ComPort;  /* Com port shared across routines */
extern char RecoveryOff, TransferPending;  /* Used together in AutoZmodem */
extern char ReceiveProtocols[];  /* Shared by Download and Upload */
extern char far *SendProtocols[];  /* Shared by Download and Upload */
extern char UploadList[];  /* Upload list shared across routines */
extern void far *UploadTail;  /* Upload tail shared across routines */
extern int XferMode, XferwinValue5, TransferValue;  /* Used together in Download */
extern char TransferTxtDownload[], TransferTxtDownloadWindow[];  /* Used together in AutoZmodem */
extern char TransferTxtTransferBuffers[], TransferTxtDownloadProtocols[];  /* Used together in Download */
extern char TransferTxtEnterFilenameRece[], TransferTxtBlank[];  /* Used together in Download */
extern char TransferTxtSpecifyOnlyOneFil[];  /* Display text for Download */
extern void far *XferWindow;  /* Transfer window shared across routines */
extern void far FullMouse();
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
extern void far TrimRight();
extern void far TrimLeft();
extern void far farfree();
extern int far Choose();
extern void far Message();
extern int far Prompt();
extern void far CloseWindow();
extern void far LowMemory();
extern int far KermitReceive();
extern int far YReceive();
extern int far XReceive1K();
extern int far XReceive();
extern void far TransferError();
extern void far Capture();
extern int far ZmodemReceive();

/* Local call target for BCC. The object joiner resolves RunExtension in its own module. */
void far RunExtension() {}
/* Local call target for BCC. The object joiner resolves TransferWindow in its own module. */
void far *far TransferWindow() {}

/* Prompt for a download protocol and receive files from the host. Called by KeyDownload. */
void far Download(void)
{
    char far *probe;  /* Result from GetMemory */
    int framed;  /* Framed */
    char name[128];  /* Passed to TrimLeft */
    int status, proto;  /* Result from XReceive, Result from Choose */

    framed = 1;
    XferMode = 0;
    proto = Choose(100, 90, 10, ReceiveProtocols,
                   TransferTxtDownloadProtocols, 0, -1);
    FullMouse();
    if (proto < 0 || proto == 9)
        return;
    TransferValue = 1;
    if (proto == 0) {
        Capture();
        return;
    }
    *TransferBuf = 0;
    name[0] = 0;
    if (proto != 5 && proto != 6 && proto != 7 && proto != 8) {
        framed = 0;
        for (;;) {
            if (!Prompt(50, 40, name, 60, TransferTxtEnterFilenameRece, -1))
                return;
            TrimLeft(name);
            TrimRight(name);
            strupr(name);
            if (strstr(name, TransferTxtBlank))
                Message(-1, TransferTxtSpecifyOnlyOneFil);
            else
                break;
        }
        strcpy(TransferBuf, name);
    }
    if (proto == 8)
        framed = 0;
    XferwinValue5 = framed;
    if ((XferWindow = TransferWindow(SendProtocols[proto],
                                     TransferTxtDownload, 0,
                                     framed)) == NULL) {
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
    if (TestCarrier(ComPort) == 128) {
        switch (proto) {
        case 1:
            if ((status = XReceive(ComPort, TransferBuf, XferStatus,
                                   UpdateXfer, 1007, 27, 1008, 1006, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 2:
            if ((status = XReceive(ComPort, TransferBuf, XferStatus,
                                   UpdateXfer, 1007, 27, 1006, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 3:
            if ((status = XReceive1K(ComPort, TransferBuf, XferStatus,
                                     UpdateXfer, 1007, 27, 1006, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 4:
            if ((status = XReceive1K(ComPort, TransferBuf, XferStatus,
                                     UpdateXfer, 1007, 27, 1006, 1011,
                                     0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 5:
            if ((status = YReceive(ComPort, XferStatus, UpdateXfer,
                                   1007, 27, 1006, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 6:
            if ((status = YReceive(ComPort, XferStatus, UpdateXfer,
                                   1007, 27, 1006, 1011, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 7:
            XferMode = 1;
            if (RecoveryOff) {
                if ((status = ZmodemReceive(ComPort, XferStatus, UpdateXfer,
                                            1007, 27, 1006, 1014, 0)) < 0) {
                    RingBell();
                    TransferError(status, 1);
                }
            } else {
                if ((status = ZmodemReceive(ComPort, XferStatus, UpdateXfer,
                                            1007, 27, 1006, 1014, 1013,
                                            0)) < 0) {
                    RingBell();
                    TransferError(status, 1);
                }
            }
            TransferPending = 1;
            break;
        case 8:
            if ((status = KermitReceive(ComPort, XferStatus, UpdateXfer,
                                        1007, 27, 1006, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        }
    } else {
        switch (proto) {
        case 1:
            if ((status = XReceive(ComPort, TransferBuf, XferStatus,
                                   UpdateXfer, 1007, 27, 1008, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 2:
            if ((status = XReceive(ComPort, TransferBuf, XferStatus,
                                   UpdateXfer, 1007, 27, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 3:
            if ((status = XReceive1K(ComPort, TransferBuf, XferStatus,
                                     UpdateXfer, 1007, 27, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 4:
            if ((status = XReceive1K(ComPort, TransferBuf, XferStatus,
                                     UpdateXfer, 1007, 27, 1011, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 5:
            if ((status = YReceive(ComPort, XferStatus, UpdateXfer,
                                   1007, 27, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 6:
            if ((status = YReceive(ComPort, XferStatus, UpdateXfer,
                                   1007, 27, 1011, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        case 7:
            XferMode = 1;
            if (RecoveryOff) {
                if ((status = ZmodemReceive(ComPort, XferStatus, UpdateXfer,
                                            1007, 27, 1014, 0)) < 0) {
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
            TransferPending = 1;
            break;
        case 8:
            if ((status = KermitReceive(ComPort, XferStatus, UpdateXfer,
                                        1007, 27, 0)) < 0) {
                RingBell();
                TransferError(status, 1);
            }
            break;
        }
    }
    if (status >= 0)
        Trill();
    SetFileOpen(OpenStream);
    if (status < 0 && UploadTail)
        ListDelete(UploadList, UploadTail, 1);
    CloseWindow(XferWindow);
    ShowMouse();
    RunExtension();
}
