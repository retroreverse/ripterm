/* Set the UART parameters and enable flow control. */

#include <dos.h>

typedef struct {
    char info[10];
    int error;
    char state[30];
    int (far *flow)();
    void far *reserved;
    int (far *rts)();
} Port;

extern Port far *ComPort;
extern unsigned ComPortSeg, BaudRateHi;
#define PORT MK_FP(ComPortSeg, (unsigned)ComPort)
extern int PortNumber;
extern int Parity;
extern int StopBits;
extern int DataBits;
extern int HistoryLimitHi[];
extern unsigned BaudRate;
extern int FlowFlags;
extern int PhoneDetail[];
extern char ShellFlag;
extern char CmdlineFlag2;
extern char ComsetupFmtPortHardwareS[];
extern char ComsetupFmtOpenPortS[];
extern char ComsetupTxtRiptermCnf[];
extern char ComsetupFmtRtsCtsOnS[];
extern char ComsetupTxtCtsInactiveSoRtsC[];
extern char ComsetupFmtRtsCtsOffS[];
extern int far unlink();
extern long far OpenUart();
extern int far SetHardware();
extern int far TestCts();
extern long far CallPortHook();
extern int far IrqPriority();
extern int far Message();
extern int far Quit();

int far ParityChar() { }

int far StartPort(void)
{
    int error;

    if (error = SetHardware(PortNumber - 1, HistoryLimitHi[PortNumber],
        PhoneDetail[PortNumber])) {
        Message(-1, ComsetupFmtPortHardwareS, CallPortHook(error));
        return 0;
    }
    /* OpenUart returns the offset in AX */
    ComPortSeg = FP_SEG(OpenUart(PortNumber - 1, MK_FP(BaudRateHi, BaudRate),
                                 ParityChar(Parity), DataBits, StopBits));
    FP_OFF(ComPort) = _AX;
    if (ComPort->error) {
        Message(-1, ComsetupFmtOpenPortS, CallPortHook(ComPort->error));
        if (ComPort->error == -14 && !ShellFlag) {
            if (!CmdlineFlag2) {
                unlink(ComsetupTxtRiptermCnf);
            }
            Quit(99);
        }
        return 0;
    }
    ComPort->rts(PORT, 1);
    IrqPriority(HistoryLimitHi[PortNumber]);
    if (FlowFlags & 2) {
        if ((error = ComPort->flow(PORT, 1)) < 0) {
            Message(-1, ComsetupFmtRtsCtsOnS, CallPortHook(error));
        } else {
            if ((TestCts(PORT)) <= 0) {
                ComPort->flow(PORT, 0);
                FlowFlags &= -3;
                Message(-1, ComsetupTxtCtsInactiveSoRtsC);
            }
        }
    } else {
        if ((error = ComPort->flow(PORT, 0)) < 0) {
            Message(-1, ComsetupFmtRtsCtsOffS, CallPortHook(error));
        }
        return 1;
    }
    return 1;
}
