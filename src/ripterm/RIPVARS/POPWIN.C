/* Pop window. */

extern char far *ComPort;  /* Com port shared across routines */
extern int VarValue3;  /* Shared by PopWindow and PushWindow */
extern char VarValue[];  /* Shared by PopWindow and PushWindow */
extern char VarBuf3[];  /* Working buffer used by PopWindow */
extern int far unlink();
extern int far strcpy();
extern int far KeyClick();
extern int far SuspendMouse();
extern int far ResumeMouse();
extern int far HideCaret();

/* Local call target for BCC. The object joiner resolves LoadWindow in its own module. */
int far LoadWindow() { }

/* Pop window. Uses KeyClick and ResumeMouse. */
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
