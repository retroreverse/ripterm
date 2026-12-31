/* Set the UART parameters and enable flow control. */

#include <dos.h>

typedef struct {
    char info[10];  /* Info */
    int error;  /* Error code */
    char state[30];  /* State */
    int (far *flow)();  /* Flow callback */
    void far *reserved;  /* Reserved */
    int (far *rts)();  /* Rts callback */
} Port;

extern Port far *ComPort;  /* Com port shared across routines */
extern unsigned ComPortSeg, BaudRateHi;  /* Used together in StartPort */
#define PORT MK_FP(ComPortSeg, (unsigned)ComPort)
extern int PortNumber;  /* Port number shared across routines */
extern int Parity;  /* Parity shared across routines */
extern int StopBits;  /* Stop bits shared across routines */
extern int DataBits;  /* Data bits shared across routines */
extern int HistoryLimitHi[];  /* Referenced by StartPort */
extern unsigned BaudRate;  /* Baud rate shared across routines */
extern int FlowFlags;  /* Flow flags shared across routines */
extern int PhoneDetail[];  /* Phone detail shared across routines */
extern char ShellFlag;  /* Shell flag shared across routines */
extern char CmdlineFlag2;  /* Cmdline flag 2 shared across routines */
extern char ComsetupFmtPortHardwareS[];  /* Format template for StartPort */
extern char ComsetupFmtOpenPortS[];  /* Format template for StartPort */
extern char ComsetupTxtRiptermCnf[];  /* Display text for StartPort */
extern char ComsetupFmtRtsCtsOnS[];  /* Format template for StartPort */
extern char ComsetupTxtCtsInactiveSoRtsC[];  /* Display text for StartPort */
extern char ComsetupFmtRtsCtsOffS[];  /* Format template for StartPort */
extern int far unlink();
extern long far OpenUart();
extern int far SetHardware();
extern int far TestCts();
extern long far CallPortHook();
extern int far IrqPriority();
extern int far Message();
extern int far Quit();

/* Local call target for BCC. The object joiner resolves ParityChar in its own module. */
int far ParityChar() { }

/* Set the UART parameters and enable flow control. Uses SetHardware and TestCts. */
int far StartPort(void)
{
    int error;  /* Result from SetHardware */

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
