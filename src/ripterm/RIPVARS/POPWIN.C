/* Pop window. */

extern char far *ComPort;
extern int VarValue3;
extern char VarValue[];
extern char VarBuf3[];
extern int far unlink();
extern int far strcpy();
extern int far KeyClick();
extern int far SuspendMouse();
extern int far ResumeMouse();
extern int far HideCaret();

int far LoadWindow() { }

void far PopWindow(long window, int flags)
{
    if (!VarValue3) {
        KeyClick();
    } else {
        strcpy(VarBuf3, window);
        SuspendMouse();
        HideCaret();
        ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 1);
        LoadWindow(VarValue);
        if (flags) {
            unlink(VarBuf3);
        }
        ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 0);
        ResumeMouse();
    }
}
