/* Prompt for an upload protocol and send files to the host. */

#include <mem.h>
#include <string.h>

extern char far *TransferBuf;
extern void far *ComPort;
extern int DataBits;
extern char UploadDir[];
extern char TransferPending;
extern char ReceiveProtocols[];
extern char far *SendProtocols[];
extern int XferMode, XferwinValue5, TransferValue;
extern char TransferTxtTransferBuffers[], TransferTxtBlank[];
extern char TransferTxtSpecifyOnlyOneFil[], TransferTxtUploadProtocols[];
extern char TransferTxtUploadWhatFileS[], TransferTxtUpload[];
extern char TransferTxtUploadWindow[];
extern char far *WorkBuf;
extern void far *XferWindow;
extern void far FullMouse();
extern char far *far GetMemory();
extern void far XferStatus();
extern void far StartClock();
extern void far UpdateXfer();
extern void far CleanPath();
extern void far RingBell();
extern void far Trill();
extern int far TestCarrier();
extern void far ShowMouse();
extern void far HideMouse();
extern void far TrimRight();
extern void far TrimLeft();
extern char far *far Format();
extern void far farfree();
extern int far Choose();
extern void far Message();
extern int far Prompt();
extern void far CloseWindow();
extern void far LowMemory();
extern void far SendAsciiFile();
extern int far KermitSend();
extern int far YSend();
extern int far XSend1K();
extern int far XSend();
extern void far TransferError();
extern int far ZmodemSend();

void far RunExtension() {}
void far *far TransferWindow() {}

void far Upload(void)
{
    char far *probe;
    char name[128];
    int status, proto;

    name[0] = 0;
    *TransferBuf = 0;
    XferMode = 0;
    proto = Choose(100, 90, 10, ReceiveProtocols,
                   TransferTxtUploadProtocols, 0, -1);
    FullMouse();
    if (proto < 0 || proto == 9)
        return;
    TransferValue = 1;
    for (;;) {
        if (!Prompt(50, 40, name, 60,
                    Format(TransferTxtUploadWhatFileS,
                           SendProtocols[proto]), -1))
            return;
        TrimLeft(name);
        TrimRight(name);
        strupr(name);
        if (strstr(name, TransferTxtBlank) &&
            proto != 5 && proto != 6 && proto != 7 && proto != 8)
            Message(-1, TransferTxtSpecifyOnlyOneFil);
        else
            break;
    }
    strcpy(TransferBuf, name);
    CleanPath(TransferBuf, WorkBuf, UploadDir);
    setmem(TransferBuf, 1024, 0);
    strncpy(TransferBuf, WorkBuf, 1023);
    if (proto == 0) {
        SendAsciiFile(TransferBuf);
        return;
    }
    XferwinValue5 = 1;
    if ((XferWindow = TransferWindow(SendProtocols[proto],
                                     TransferTxtUpload, 0, 1)) == NULL) {
        LowMemory(0L, TransferTxtUploadWindow);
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
    HideMouse();
    if (TestCarrier(ComPort) == 0x80) {
        switch (proto) {
        case 1:
            if ((status = XSend(ComPort, TransferBuf, XferStatus,
                                UpdateXfer, 1007, 27, 1008, 1006, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 2:
            if ((status = XSend(ComPort, TransferBuf, XferStatus,
                                UpdateXfer, 1007, 27, 1006, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 3:
            if ((status = XSend1K(ComPort, TransferBuf, XferStatus,
                                  UpdateXfer, 1007, 27, 1006, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 4:
            if ((status = XSend1K(ComPort, TransferBuf, XferStatus,
                                  UpdateXfer, 1007, 27, 1006, 1011, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 5:
            if ((status = YSend(ComPort, TransferBuf, XferStatus,
                                UpdateXfer, 1007, 27, 1006, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 6:
            if ((status = YSend(ComPort, TransferBuf, XferStatus,
                                UpdateXfer, 1007, 27, 1006, 1011, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 7:
            XferMode = 1;
            if ((status = ZmodemSend(ComPort, TransferBuf, XferStatus,
                                     UpdateXfer, 1007, 27, 1006, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            TransferPending = 1;
            break;
        case 8:
            if (DataBits == 7) {
                if ((status = KermitSend(ComPort, TransferBuf, XferStatus,
                                         UpdateXfer, 1007, 27, 1002, 1006,
                                         0)) < 0) {
                    RingBell();
                    TransferError(status, 0);
                }
            } else {
                if ((status = KermitSend(ComPort, TransferBuf, XferStatus,
                                         UpdateXfer, 1007, 27, 1006, 0)) < 0) {
                    RingBell();
                    TransferError(status, 0);
                }
            }
            break;
        }
    } else {
        switch (proto) {
        case 1:
            if ((status = XSend(ComPort, TransferBuf, XferStatus,
                                UpdateXfer, 1007, 27, 1008, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 2:
            if ((status = XSend(ComPort, TransferBuf, XferStatus,
                                UpdateXfer, 1007, 27, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 3:
            if ((status = XSend1K(ComPort, TransferBuf, XferStatus,
                                  UpdateXfer, 1007, 27, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 4:
            if ((status = XSend1K(ComPort, TransferBuf, XferStatus,
                                  UpdateXfer, 1007, 27, 1011, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 5:
            if ((status = YSend(ComPort, TransferBuf, XferStatus,
                                UpdateXfer, 1007, 27, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 6:
            if ((status = YSend(ComPort, TransferBuf, XferStatus,
                                UpdateXfer, 1007, 27, 1011, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            break;
        case 7:
            XferMode = 1;
            if ((status = ZmodemSend(ComPort, TransferBuf, XferStatus,
                                     UpdateXfer, 1007, 27, 0)) < 0) {
                RingBell();
                TransferError(status, 0);
            }
            TransferPending = 1;
            break;
        case 8:
            if (DataBits == 7) {
                if ((status = KermitSend(ComPort, TransferBuf, XferStatus,
                                         UpdateXfer, 1007, 27, 1002, 0)) < 0) {
                    RingBell();
                    TransferError(status, 0);
                }
            } else {
                if ((status = KermitSend(ComPort, TransferBuf, XferStatus,
                                         UpdateXfer, 1007, 27, 0)) < 0) {
                    RingBell();
                    TransferError(status, 0);
                }
            }
            break;
        }
    }
    if (status >= 0)
        Trill();
    CloseWindow(XferWindow);
    ShowMouse();
    RunExtension();
}
