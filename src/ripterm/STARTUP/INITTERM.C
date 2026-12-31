/* Init terminal. */

#include <stdio.h>

typedef struct {
    char ext[4];
    int mode;
} AppEntry;

typedef struct {
    int pad1[4];
    int status;
    int pad2[5];
    int hotKeys;
} SetupRec;

extern int Com1Base;
extern int Com2Base;
extern int Com3Base;
extern int Com4Base;
extern char LastCarrier;
extern char StatusFlag;
extern char far *EscapeBuf;
extern char far *EscapeText;
extern char far *EscapeState;
extern char far *RipArgs;
extern char far *RipText;
extern void far *Buttons;
extern char far *CaptureBuf;
extern char far *TransferBuf;
extern char far *InitBuf;
extern char OnlineStart;
extern SetupRec far *Setup;
extern char TerminalFlag;
extern int DefaultStatus;
extern int Keyboard101;
extern int Com1Addr;
extern int Com2Addr;
extern int Com3Addr;
extern int Com4Addr;
extern char HotKeysOff;
extern char far *MessageBuf;
extern char far *RipBuffer;
extern int GraphicsMode;
extern char CmdlineFlag;
extern char StatusFlag2;
extern char UseModem;
extern char ShellFlag;
extern unsigned char FontNumber;
extern void far *FontreadValue;
extern int StartupValue;
extern char TermTxtRiptermPho[];
extern AppEntry AppExtension[];
extern char StartupTxtInsufficientMemory[];
extern char StartupTxtRiptermHlp[];
extern char StartupTxtFonts[];
extern char StartupTxtCr[];
extern char StartupTxtRiptermFnt[];
extern char StartupTxtFileMissingRipterm[];
extern char StartupTxtFileMissingRipterm2[];
extern char StartupTxtRiptermRes[];
extern char StartupTxtFileMissingRipterm3[];
extern char StartupTxtIcons[];
extern char StartupTxtIcons2[];
extern char StartupTxtFonts2[];
extern char StartupTxtRipterm[];
extern char StartupTxtCannotBeLoadedDire[];
extern char StartupTxtCantOpenExternalAp[];
extern char StartupFmtCantReadApplicatio[];
extern char StartupTxtUnableOpenFontRipt[];
extern char StartupTxtInsufficientMemory2[];
extern char StartupTxtRiptermKey[];
extern int MouseEnabled;
extern char AppData[];
extern int AppMode;
extern char SavedLocks;
extern int MenuHeight;
extern char far *ButtonText[];
extern int MaxY;
extern int MaxX;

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

int far InitBuffers(void) {}
void far CountLines(void) {}
int far StartGraphics(int mode) {}
void far * far ClearAlloc(unsigned size) {}

void far InitTerminal(int argc, char far * far *argv)
{
    int idx;
    int fd;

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
    if ((EscapeBuf = ClearAlloc(0x28)) == 0)
        Quit(99);
    if ((EscapeText = ClearAlloc(0x50)) == 0)
        Quit(99);
    if ((EscapeState = ClearAlloc(0x50)) == 0)
        Quit(99);
    if ((RipArgs = ClearAlloc(0x400)) == 0)
        Quit(99);
    if ((RipText = ClearAlloc(0x400)) == 0)
        Quit(99);
    if ((Buttons = ClearAlloc(0x2400)) == 0)
        Quit(99);
    if ((CaptureBuf = ClearAlloc(0x3d)) == 0)
        Quit(99);
    if ((TransferBuf = ClearAlloc(0x400)) == 0)
        Quit(99);
    if ((InitBuf = ClearAlloc(0x101)) == 0)
        Quit(99);
    if ((RipBuffer = ClearAlloc(0x1000)) == 0)
        Quit(99);
    setmem(ButtonText, 0x90, 0);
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
    setmem(Buttons, 0x2400, 0);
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
        ClearShift(0x10);
        Setup->hotKeys = 0;
    } else {
        SetShift(0x10);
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
