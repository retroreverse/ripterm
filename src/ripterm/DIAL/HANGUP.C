/* Drop the line or send the modem hangup sequence. */

typedef struct {
    int left, top;
} Window;

#include <dos.h>

typedef struct {
    char state[50];
    int (far *rts)();
    int (far *dtr)();
} Port;

extern Port far *ComPort;
extern unsigned ComPortSeg;
#define PORT MK_FP(ComPortSeg, (unsigned)ComPort)
extern char DtrHangup;
extern int TransferValue;
extern char DialTxtDisconnecting[];
extern char DialTxtText[];
extern char DialTxtHangupFailed[];
extern int far bar();
extern int far setfillstyle();
extern int far JustifyLeft();
extern int far SystemFace();
extern int far ColorText();
extern int far DrawStatus();
extern int far KeyClick();
extern int far TestCarrier();
extern int far TxEmpty();
extern int far PortString();
extern int far WaitTicks();
extern int far AtHook();
extern int far SetReplyTime();
extern int far ShowMouse();
extern int far HideMouse();
extern int far CloseWindow();
extern long far OpenWindow();

void far HangUp(void)
{
    Window far *window;

    TransferValue = 1;
    if ((window = (Window far *)OpenWindow(200, 100, 225, 60, 7, 7, 13))) {
        SystemFace();
        JustifyLeft();
        ColorText(0, window->left + 50, window->top + 27,
            DialTxtDisconnecting);
    }
    if (DtrHangup != 0) {
        ComPort->dtr(PORT, 0);
        ComPort->rts(PORT, 0);
        WaitTicks(54);
        ComPort->dtr(PORT, 1);
        ComPort->rts(PORT, 1);
        if ((TestCarrier(PORT)) == 128) {
            SetReplyTime(990L, 0L);
            while (!TxEmpty(PORT))
                ;
            WaitTicks(19);
            PortString(PORT, DialTxtText, -1);
            while (!TxEmpty(PORT))
                ;
            WaitTicks(36);
            if (AtHook(PORT, 0))
                goto failed;
            goto done;
        }
        sleep(1);
    } else {
        SetReplyTime(990L, 0L);
        while (!TxEmpty(PORT))
            ;
        WaitTicks(19);
        PortString(PORT, DialTxtText, -1);
        while (!TxEmpty(PORT))
            ;
        WaitTicks(36);
        if (AtHook(PORT, 0)) {
failed:
            setfillstyle(1, 7);
            bar(window->left + 48, window->top + 25, window->left + 188,
                window->top + 35);
            KeyClick();
            ColorText(4, window->left + 58, window->top + 27,
                DialTxtHangupFailed);
            sleep(2);
        }
    }
done:
    if (window) {
        CloseWindow(window);
    }
    HideMouse();
    DrawStatus();
    ShowMouse();
}
