/* Push window. */

extern char far *ComPort;  /* Com port shared across routines */
extern int VarValue3;  /* Shared by PopWindow and PushWindow */
extern char VarTxtUnableDetermineCli[];  /* Display text for PushWindow */
extern char VarValue[];  /* Shared by PopWindow and PushWindow */
extern int PushWindowValue3;  /* Referenced by PushWindow */
extern int PushWindowValue2;  /* Referenced by PushWindow */
extern int PushWindowBuf;  /* Working buffer used by PushWindow */
extern int PushWindowValue;  /* Referenced by PushWindow */
extern char VarBuf3[];  /* Working buffer used by PopWindow */
extern int far setmem(char far *, int, char);
extern int far strcpy();
extern int far SuspendMouse();
extern int far ResumeMouse();
extern int far HideCaret();
extern int far Message();
extern int far SplitPanes();
extern int far SizePanes();

/* Local call target for BCC. The object joiner resolves SaveWindow in its own module. */
int far SaveWindow() { }

/* Push window. Uses SuspendMouse and ResumeMouse. */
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
