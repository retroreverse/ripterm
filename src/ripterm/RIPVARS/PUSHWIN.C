/* Push window. */

extern char far *ComPort;
extern int VarValue3;
extern char VarTxtUnableDetermineCli[];
extern char VarValue[];
extern int PushWindowValue3;
extern int PushWindowValue2;
extern int PushWindowBuf;
extern int PushWindowValue;
extern char VarBuf3[];
extern int far setmem(char far *, int, char);
extern int far strcpy();
extern int far SuspendMouse();
extern int far ResumeMouse();
extern int far HideCaret();
extern int far Message();
extern int far SplitPanes();
extern int far SizePanes();

int far SaveWindow() { }

void far PushWindow(long window)
{
    SuspendMouse();
    HideCaret();
    setmem(VarValue, 75, (char)0);
    (*(int *)VarValue) = 0;
    PushWindowValue3 = 0;
    PushWindowValue2 = 640;
    PushWindowBuf = 350;
    PushWindowValue = 16;
    SplitPanes(VarValue);
    if (!(SizePanes(VarValue))) {
        Message(-1, VarTxtUnableDetermineCli);
    } else {
        strcpy(VarBuf3, window);
        ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 1);
        SaveWindow(VarValue);
        ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 0);
        ResumeMouse();
        VarValue3 = 1;
    }
}
