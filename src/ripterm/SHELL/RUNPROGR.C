/* Run a DOS program and restore the terminal screen. */

#include <dir.h>
#include <dos.h>
#include <stdlib.h>
#include <mem.h>
#include <string.h>

#pragma option -a-

typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
    char strips[52];  /* Strips */
    int colors;  /* Colors */
    char name[13];  /* Name string */
} Screen;

typedef struct Port {
    char state[30];  /* State */
    int (*close)(struct Port *);  /* Close callback */
    char queue[72];  /* Queue */
    void (*pause)(struct Port *, int);  /* Pause callback */
} Port;

extern Port *ComPort;  /* Com port shared across routines */
extern unsigned ComPortSeg;  /* Com port seg shared across routines */
extern char *TermPromptRiptermPGPtr;  /* Referenced by RunProgram */
extern char SwapMemory, ShellFlag;  /* Used together in RunProgram */
extern int GraphicsMode, RunProgramValue, MouseEnabled;  /* Used together in RunProgram */
extern int SavedPalette[], CrtStatus;  /* Used together in RipCommand */
extern char ShellTxtRipshell[], ShellTxtUnableOpenGraphics[];  /* Used together in RunProgram */
extern char ShellTxtCouldntFindCommand[], ShellTxtCouldntFindAnIret[];  /* Used together in RunProgram */
extern char ShellTxtInterruptBadPlace[], ShellTxtTriedSaveTooManyIn[];  /* Used together in RunProgram */
extern char ShellTxtRequestedMemoryUna[], ShellTxtFailedExecingComma[];  /* Used together in RunProgram */
extern char ShellTxtTempFileGone[], ShellTxtCantCreateSaveFile[];  /* Used together in RunProgram */
extern char ShellTxtUnknownError[], ShellFmtS[];  /* Used together in RunProgram */
extern void HideMouse(void), HideCaret(void), ShowMouse(void);
extern void closegraph(void), SetPortMode(void), StartPort(void);
extern void BlinkCaret(void), Message(int, char *, ...), Quit(int);
extern void SplitPanes(Screen *), WritePanes(Screen *);
extern void ReadPanes(Screen *, int);
extern void ErrorBox(char *), WriteAttr(int, int);
extern int SizePanes(Screen *), StartGraphics(int), SwapExec(int, int, char *);

#define PortPtr ((Port *)MK_FP(ComPortSeg, FP_OFF(ComPort)))

/* Run a DOS program and restore the terminal screen. Uses HideMouse and Message. */
void RunProgram(char *command, int wait)
{
    int palette;  /* Palette */
    char *error;  /* Local copy of ShellTxtCouldntFindCommand */
    Screen screen;  /* Passed to setmem */
    char home[128], path[128];  /* Passed to getcwd, Passed to strcpy */
    int drive, result, i;  /* Result from getdisk, Result from SwapExec */

    HideMouse();
    setmem(&screen, sizeof(screen), 0);
    screen.x = 0;
    screen.y = 0;
    screen.width = 640;
    screen.height = 350;
    screen.colors = 16;
    SplitPanes(&screen);
    if (!SizePanes(&screen))
        return;
    strcpy(screen.name, ShellTxtRipshell);
    HideCaret();
    HideMouse();
    ComPort->pause(PortPtr, 1);
    WritePanes(&screen);
    HideMouse();
    closegraph();
    GraphicsMode = 0;
    drive = getdisk();
    getcwd(home, 128);
    if (RunProgramValue == -1) {
        RunProgramValue = drive;
        strcpy(path, home);
    } else if (drive != RunProgramValue || strcmp(path, home)) {
        setdisk(RunProgramValue);
        chdir(path);
    }
    if (ShellFlag && PortPtr) {
        SetPortMode();
        if (ComPort->close(PortPtr) >= 0) {
            ComPortSeg = 0;
            FP_OFF(ComPort) = 0;
        }
    }
    putenv(TermPromptRiptermPGPtr);
    if (SwapMemory) {
        if (wait)
            result = SwapExec(-1, 8, command);
        else
            result = SwapExec(-1, 0, command);
    } else {
        if (wait)
            result = SwapExec(-1, 12, command);
        else
            result = SwapExec(-1, 4, command);
    }
    StartPort();
    RunProgramValue = getdisk();
    getcwd(path, 128);
    setdisk(drive);
    chdir(home);
    if (!StartGraphics(0)) {
        ErrorBox(ShellTxtUnableOpenGraphics);
        Quit(85);
    }
    for (i = 0; i < 16; i++) {
        WriteAttr(i, SavedPalette[i]);
        palette = 1;
    }
    if (palette) {
        inportb(CrtStatus);
        outportb(0x3c0, 32);
        inportb(CrtStatus);
    }
    ReadPanes(&screen, 1);
    HideMouse();
    BlinkCaret();
    MouseEnabled = 1;
    ShowMouse();
    ComPort->pause(PortPtr, 0);
    if (result) {
        switch (result) {
        case 1: error = ShellTxtCouldntFindCommand; break;
        case 2: error = ShellTxtCouldntFindAnIret; break;
        case 3: error = ShellTxtInterruptBadPlace; break;
        case 4: error = ShellTxtTriedSaveTooManyIn; break;
        case 5: error = ShellTxtRequestedMemoryUna; break;
        case 6: error = ShellTxtFailedExecingComma; break;
        case 7: error = ShellTxtTempFileGone; break;
        case 8: error = ShellTxtCantCreateSaveFile; break;
        default: error = ShellTxtUnknownError;
        }
        Message(-1, ShellFmtS, error);
    }
}
