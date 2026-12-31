/* Init terminal. */

#include <stdio.h>

typedef struct {
    char ext[4];  /* Ext */
    int mode;  /* Operating mode */
} AppEntry;

typedef struct {
    int pad1[4];  /* Layout padding */
    int status;  /* Operation status */
    int pad2[5];  /* Layout padding */
    int hotKeys;  /* Hot keys */
} SetupRec;

extern int Com1Base;  /* Referenced by InitTerminal */
extern int Com2Base;  /* Referenced by InitTerminal */
extern int Com3Base;  /* Referenced by InitTerminal */
extern int Com4Base;  /* Referenced by InitTerminal */
extern char LastCarrier;  /* Last carrier shared across routines */
extern char StatusFlag;  /* Status flag shared across routines */
extern char far *EscapeBuf;  /* Working buffer used by DoEscape */
extern char far *EscapeText;  /* Escape text shared across routines */
extern char far *EscapeState;  /* Shared by ReadEscape and InitTerminal */
extern char far *RipArgs;  /* RIP arguments shared across routines */
extern char far *RipText;  /* RIP text shared across routines */
extern void far *Buttons;  /* Buttons shared across routines */
extern char far *CaptureBuf;  /* Working buffer used by Capture */
extern char far *TransferBuf;  /* Working buffer used by DrawButton */
extern char far *InitBuf;  /* Working buffer used by InitTerminal */
extern char OnlineStart;  /* Online start shared across routines */
extern SetupRec far *Setup;  /* Setup shared across routines */
extern char TerminalFlag;  /* Terminal flag shared across routines */
extern int DefaultStatus;  /* Default status shared across routines */
extern int Keyboard101;  /* Keyboard 101 shared across routines */
extern int Com1Addr;  /* Referenced by InitTerminal */
extern int Com2Addr;  /* Referenced by InitTerminal */
extern int Com3Addr;  /* Shared by LoadConfig and InitTerminal */
extern int Com4Addr;  /* Shared by LoadConfig and InitTerminal */
extern char HotKeysOff;  /* Hot keys off shared across routines */
extern char far *MessageBuf;  /* Working buffer used by AboutPanel */
extern char far *RipBuffer;  /* RIP buffer shared across routines */
extern int GraphicsMode;  /* Graphics mode shared across routines */
extern char CmdlineFlag;  /* Shared by ParseArgs and InitTerminal */
extern char StatusFlag2;  /* Shared by InitTerminal and DrawStatus */
extern char UseModem;  /* Use modem shared across routines */
extern char ShellFlag;  /* Shell flag shared across routines */
extern unsigned char FontNumber;  /* Font number shared across routines */
extern void far *FontreadValue;  /* Fontread value shared across routines */
extern int StartupValue;  /* Shared by FindFont and InitTerminal */
extern char TermTxtRiptermPho[];  /* Display text for ParseArgs */
extern AppEntry AppExtension[];  /* App extension shared across routines */
extern char StartupTxtInsufficientMemory[];  /* Display text for InitBuffers */
extern char StartupTxtRiptermHlp[];  /* Display text for InitBuffers */
extern char StartupTxtFonts[];  /* Display text for InitTerminal */
extern char StartupTxtCr[];  /* Display text for InitTerminal */
extern char StartupTxtRiptermFnt[];  /* Display text for InitTerminal */
extern char StartupTxtFileMissingRipterm[];  /* Display text for InitTerminal */
extern char StartupTxtFileMissingRipterm2[];  /* Display text for InitTerminal */
extern char StartupTxtRiptermRes[];  /* Display text for InitTerminal */
extern char StartupTxtFileMissingRipterm3[];  /* Display text for InitTerminal */
extern char StartupTxtIcons[];  /* Display text for InitTerminal */
extern char StartupTxtIcons2[];  /* Display text for InitTerminal */
extern char StartupTxtFonts2[];  /* Display text for InitTerminal */
extern char StartupTxtRipterm[];  /* Display text for InitTerminal */
extern char StartupTxtCannotBeLoadedDire[];  /* Display text for InitTerminal */
extern char StartupTxtCantOpenExternalAp[];  /* Display text for InitTerminal */
extern char StartupFmtCantReadApplicatio[];  /* Format template for InitTerminal */
extern char StartupTxtUnableOpenFontRipt[];  /* Display text for InitTerminal */
extern char StartupTxtInsufficientMemory2[];  /* Display text for InitTerminal */
extern char StartupTxtRiptermKey[];  /* Display text for InitTerminal */
extern int MouseEnabled;  /* Mouse enabled shared across routines */
extern char AppData[];  /* Shared by EditApps and InitTerminal */
extern int AppMode;  /* App mode shared across routines */
extern char SavedLocks;  /* Shared by Quit and InitTerminal */
extern int MenuHeight;  /* Menu height shared across routines */
extern char far *ButtonText[];  /* Button text shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */

void far EGAVGA_driver_far(void);
void far _setcursortype(int type);
int far access(const char far *path, int mode);
int far bioskey(int cmd);
void far clearviewport(void);
int far close(int fd);
void far closegraph(void);
void far clrscr(void);
int far cprintf(const char far *fmt, ...);
void far exit(int status);
void far InitPen(void);
void far SendControl(char far *text);
char far Carrier(void);
void far DrawStatus(void);
void far ResetAnsi(void);
void far * far GetMemory(unsigned size);
void far WarningBell(void);
void far ResetScreen(void);
void far ShowCaret(void);
void far ImageAllocator(void far * (far *fn)(unsigned));
void far ShowMouse(void);
void far HideMouse(void);
void far SetHelp(void (far *fn)(int));
void far SetMouse(int enable);
void far SetShift(int mask);
void far ClearShift(int mask);
void far farfree(void far *block);
void far gotoxy(int x, int y);
int far mkdir(const char far *path);
void far moveto(int x, int y);
char far DialogMouse(void);
void far ErrorBox(char far *fmt, ...);
void far EditMetrics(void);
int far OpenApps(void);
int far ReadApp(int fd, int idx);
void far OpenVariables(void);
void far Banner(void);
int far TestDir(char far *path);
int far CheckDirs(void);
void far LoadConfig(void);
void far CleanTemp(void);
void far DialDefaults(void);
void far OpenDirectory(char far *path);
void far ShowHelp(int topic);
void far ShowTitle(void);
void far WaitTitle(void);
void far ReadMacros(char far *path, int flag);
void far MoveIcons(void);
void far MoveFonts(void);
void far FindCrt(void);
void far ReopenPort(void);
void far Quit(int code);
void far * far OpenFonts(char far *path);
int far FindFont(void);
int far registerfarbgidriver(void (far *driver)(void));
void far setmem(void far *dst, unsigned len, char val);
void far setviewport(int l, int t, int r, int b, int clip);
char far * far strcpy(char far *dst, const char far *src);
void far textcolor(int color);

/* Local call target for BCC. The object joiner resolves InitBuffers in its own module. */
int far InitBuffers(void) {}
/* Local call target for BCC. The object joiner resolves CountLines in its own module. */
void far CountLines(void) {}
/* Local call target for BCC. The object joiner resolves StartGraphics in its own module. */
int far StartGraphics(int mode) {}
/* Local call target for BCC. The object joiner resolves ClearAlloc in its own module. */
void far * far ClearAlloc(unsigned size) {}

/* Initialize terminal. Uses FindCrt and ShowCaret. */
void far InitTerminal(int argc, char far * far *argv)
{
    int idx;
    int fd;  /* Result from OpenApps */

    FindCrt();
    if (bioskey(2) & 0x10)
        SavedLocks = 1;
    else
        SavedLocks = 0;
    StatusFlag2 = 1;
    CleanTemp();
    if (access(StartupTxtRiptermFnt, 0) != 0) {
        fprintf(stderr, StartupTxtFileMissingRipterm);
        exit(99);
    }
    if (access(StartupTxtRiptermHlp, 0) != 0) {
        fprintf(stderr, StartupTxtFileMissingRipterm2);
        exit(99);
    }
    if (access(StartupTxtRiptermRes, 0) != 0) {
        fprintf(stderr, StartupTxtFileMissingRipterm3);
        exit(99);
    }
    if (!TestDir(StartupTxtIcons))
        mkdir(StartupTxtIcons2);
    if (!TestDir(StartupTxtFonts))
        mkdir(StartupTxtFonts2);
    if (!CheckDirs()) {
        WarningBell();
        clrscr();
        gotoxy(1, 2);
        _setcursortype(2);
        textcolor(14);
        cprintf(StartupTxtRipterm);
        textcolor(12);
        cprintf(StartupTxtCannotBeLoadedDire);
        Quit(11);
    }
    LoadConfig();
    if (Com1Addr == 0)
        Com1Addr = Com1Base;
    if (Com2Addr == 0)
        Com2Addr = Com2Base;
    if (Com3Addr == 0)
        Com3Addr = Com3Base;
    if (Com4Addr == 0)
        Com4Addr = Com4Base;
    MoveIcons();
    MoveFonts();
    if (MessageBuf != 0) {
        farfree(MessageBuf);
        MessageBuf = 0;
    }
    SetHelp(ShowHelp);
    ImageAllocator(GetMemory);
    if (CmdlineFlag) {
        SetMouse(1);
        StatusFlag = DialogMouse();
    } else {
        SetMouse(0);
        StatusFlag = 0;
    }
    Banner();
    registerfarbgidriver(EGAVGA_driver_far);
    if (!StartGraphics(0))
        Quit(50);
    if ((fd = OpenApps()) == -1) {
        closegraph();
        GraphicsMode = 0;
        ErrorBox(StartupTxtCantOpenExternalAp);
        Quit(99);
    } else {
        for (idx = 0; idx < 10; idx++) {
            if (!ReadApp(fd, idx)) {
                closegraph();
                GraphicsMode = 0;
                ErrorBox(StartupFmtCantReadApplicatio, idx);
                Quit(99);
            }
            strcpy(AppExtension[idx].ext, AppData);
            AppExtension[idx].mode = AppMode;
        }
        close(fd);
    }
    HideMouse();
    ShowTitle();
    if (OpenFonts(StartupTxtRiptermFnt) == 0)
        Quit(99);
    if (!FindFont()) {
        closegraph();
        GraphicsMode = 0;
        ErrorBox(StartupTxtUnableOpenFontRipt);
        Quit(99);
    }
    if ((FontreadValue = ClearAlloc(StartupValue)) == 0) {
        closegraph();
        GraphicsMode = 0;
        ErrorBox(StartupTxtInsufficientMemory2);
        Quit(99);
    }
    if ((EscapeBuf = ClearAlloc(40)) == 0)
        Quit(99);
    if ((EscapeText = ClearAlloc(80)) == 0)
        Quit(99);
    if ((EscapeState = ClearAlloc(80)) == 0)
        Quit(99);
    if ((RipArgs = ClearAlloc(1024)) == 0)
        Quit(99);
    if ((RipText = ClearAlloc(1024)) == 0)
        Quit(99);
    if ((Buttons = ClearAlloc(9216)) == 0)
        Quit(99);
    if ((CaptureBuf = ClearAlloc(61)) == 0)
        Quit(99);
    if ((TransferBuf = ClearAlloc(1024)) == 0)
        Quit(99);
    if ((InitBuf = ClearAlloc(257)) == 0)
        Quit(99);
    if ((RipBuffer = ClearAlloc(4096)) == 0)
        Quit(99);
    setmem(ButtonText, 144, 0);
    if ((idx = InitBuffers()) > 0)
        Quit(idx);
    if (idx < 0) {
        HideMouse();
        setviewport(0, 0, MaxX, MaxY, 1);
        clearviewport();
        closegraph();
        GraphicsMode = 0;
        clrscr();
        gotoxy(1, 2);
        fprintf(stderr, StartupTxtInsufficientMemory);
        Quit(-idx);
    }
    if (TerminalFlag)
        Keyboard101 = 0;
    CountLines();
    InitPen();
    ReadMacros(StartupTxtRiptermKey, 0);
    OpenDirectory(TermTxtRiptermPho);
    moveto(0, MenuHeight + 3);
    EditMetrics();
    HideMouse();
    MouseEnabled = 0;
    setmem(Buttons, 9216, 0);
    OpenVariables();
    WaitTitle();
    StatusFlag2 = 0;
    FontNumber = 0xff;
    ResetScreen();
    ReopenPort();
    DrawStatus();
    ShellFlag = 1;
    MouseEnabled = 1;
    ShowMouse();
    LastCarrier = Carrier();
    if (!OnlineStart && (!UseModem || LastCarrier))
        SendControl(StartupTxtCr);
    DialDefaults();
    Setup->status = DefaultStatus;
    Setup->hotKeys = !HotKeysOff;
    if (HotKeysOff) {
        ClearShift(16);
        Setup->hotKeys = 0;
    } else {
        SetShift(16);
        Setup->hotKeys = 1;
    }
    bioskey(1);
    ResetAnsi();
    ShowCaret();
    if (argv)
        ;
    if (argc)
        ;
}
