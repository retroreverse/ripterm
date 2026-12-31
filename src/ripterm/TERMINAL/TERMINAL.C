/* Service the terminal, keyboard, mouse and queued RIP files. */

#include <dos.h>
#include <bios.h>
#include <graphics.h>

typedef struct {
    char header[18];  /* Header */
    int (far *read)();  /* Read callback */
    int (far *check)();  /* Check callback */
    int (far *write)();  /* Write callback */
    char state[76];  /* State */
    int (far *pause)();  /* Pause callback */
} Port;

typedef struct {
    void *next, *prev;  /* Link to the next entry, Link to the preceding entry */
    char *file;  /* File reference */
} Script;

typedef struct {
    char *name, *text;  /* Name string, Text buffer */
} Macro;

extern unsigned ScriptHead, ScriptHeadSeg, ComPort, ComPortSeg;  /* Group of 4 shared values */
extern unsigned WorkBuf, WorkSeg;  /* Used together in ClearLink */
extern int *Setup;  /* Setup shared across routines */
extern char LastCarrier, Doorway, OnlineStart, TerminalFlag;  /* Used together in Terminal */
extern char Vt102, HotKeysOff, AutoZOff, TitleEnabled, TransferPending;  /* Used together in Terminal */
extern char SpecialKey, ButtonFocus, FocusShown, RipDisabled, VarFlag4;  /* Used together in Terminal */
extern char VarFlag, ReplyFlag, ReplyCode, ReplyMode, ReplyEnd;  /* Used together in Terminal */
extern unsigned char ReplyState, ButtonCount;  /* Used together in Terminal */
extern char ScriptList[], PhoneEntry[], SystemPath[];  /* Group of 3 text or byte entries */
extern int Keyboard101, LeaveTerminal, RipFile, StartupEntry, MouseDelay;  /* Used together in Terminal */
extern int ShowAbout, PrintRemaining, ExtendedCode, SavePending;  /* Used together in Terminal */
extern int ViewLeft, ViewTop, ViewRight, ViewBottom, MaxX, MaxY;  /* Used together in AutoZmodem */
extern int ShiftState, CurrentChoice, KeyScan, KeyCode;  /* Used together in Terminal */
extern int KeyUpKey[][6], KeyTableState[][6];  /* Group of 2 shared values */
extern void (far *KeyHandlers[][3])();

extern int far Carrier(), far ReadEntry(), far EntryUsed(), far SystemDir();
extern int far RipInput(char), far KeyWaiting(), far MouseAction();
extern int far FindHotKey(), far ButtonAt();
extern void far AboutBox(), far SaveConfig(), far SuspendMouse();
extern void far DrawStatus(), far EndPaint(), far PlayRip(), far ListDelete();
extern void far Dial(), far ShowCaret(), far EchoPrinter(), far ResetReply();
extern void far EchoChar(char), far TermChar(char), far SendChar(char);
extern void far AutoZmodem(), far ResumeMouse(), far PollMouse();
extern void far FocusOff(), far FocusOn(), far ClickButton();
extern void far InvertGroup();
extern void far ToggleDoorway(), far ExpandHost(), far SendHost();
extern char *far TranslateKey();
extern Macro *far FindMacro();

#define PORT (*(Port **)&ComPort)
#define PORT_ARGS ComPort, ComPortSeg
#define SEND(c) PORT->write(PORT_ARGS, c)
#define SCRIPT (*(Script **)&ScriptHead)
#define PLAY_FILES() \
    if (MK_FP(ScriptHeadSeg, ScriptHead)) do { \
        if (SCRIPT->file) { \
            PORT->pause(PORT_ARGS, 1); \
            PlayRip(SCRIPT->file, 0); \
            PORT->pause(PORT_ARGS, 0); \
        } \
        ListDelete(ScriptList, ScriptHead, ScriptHeadSeg, 1); \
    } while (MK_FP(ScriptHeadSeg, ScriptHead));

#define MACRO_BUF ((char *)MK_FP(WorkSeg, WorkBuf) + 25000)
#define KEY_FOUND(i) (KeyUpKey[i][0] == KeyScan && \
    (ShiftState & KeyTableState[i][0]) == KeyTableState[i][0])

/* Service the terminal, keyboard, mouse and queued RIP files. Called by main. */
void far Terminal(void)
{
    int cycles = -1, ch, i, button;  /* Cycles */
    char *name;  /* Result from TranslateKey */
    Macro *macro;  /* Result from FindMacro */
    union REGS regs;  /* Regs */

    if (ShowAbout && TitleEnabled)
        AboutBox();
    if (SavePending) {
        SaveConfig();
        SavePending = 0;
    }
    if (LastCarrier != Carrier()) {
        LastCarrier = Carrier();
        SuspendMouse();
        DrawStatus();
        EndPaint();
    }
    PLAY_FILES()
    if (StartupEntry > 0) {
        if (ReadEntry(StartupEntry - 1, PhoneEntry) &&
            !EntryUsed(PhoneEntry)) {
            CurrentChoice = StartupEntry - 1;
            StartupEntry = -1;
            Dial(PhoneEntry, CurrentChoice);
            StartupEntry = -1;
        }
    } else if (OnlineStart && !SystemDir())
        *SystemPath = 0;

poll:
    do {
        KeyCode = 0;
        ShiftState = 0;
        KeyScan = 0;
        ShowCaret();
        PLAY_FILES()
        if ((KeyCode = PORT->read(PORT_ARGS)) >= 0) {
            if (Doorway) {
                if (PrintRemaining > 0) {
                    EchoPrinter(KeyCode);
                    goto poll;
                }
                if (!KeyCode) {
                    ExtendedCode = 1;
                    goto poll;
                }
                if (ExtendedCode) {
                    EchoChar(KeyCode);
                    ExtendedCode = 0;
                    goto poll;
                }
            } else if (!KeyCode)
                goto poll;
            ExtendedCode = 0;
            if (TransferPending) {
                if (KeyCode == '0' || KeyCode == 'O') {
                    ResetReply();
                    goto poll;
                }
                TransferPending = 0;
            }
            if (!RipDisabled || !RipInput(KeyCode)) {
                if (!RipFile || (KeyCode != 10 && KeyCode == 11))
                    TermChar(KeyCode);
                RipFile = 0;
            }

            if (KeyCode == '0' && ReplyState == '0' && ReplyFlag == 'B' &&
                ReplyCode == 24 && ReplyMode == '*' && ReplyEnd == '*' &&
                !AutoZOff) {
                AutoZmodem();
                ResetReply();
                MouseDelay = 0;
                goto poll;
            }
            ReplyEnd = ReplyMode;
            ReplyMode = ReplyCode;
            ReplyCode = ReplyFlag;
            ReplyFlag = ReplyState;
            ReplyState = KeyCode;
            MouseDelay = 0;
            if (++cycles % 16)
                goto poll;
        } else if (!(++cycles % 500) && LastCarrier != Carrier()) {
            cycles = 0;
            LastCarrier = !LastCarrier;
            SuspendMouse();
            DrawStatus();
        }

        ResumeMouse();
        EndPaint();
        if (KeyWaiting()) {
            if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX)
                setviewport(ViewLeft = 0, ViewTop = 0,
                            ViewRight = MaxX, ViewBottom = MaxY, 1);
            ShiftState = bioskey(2);
            KeyScan = (bioskey(1) >> 8) & 255;
            if (ShiftState & 16)
                Setup[10] = 1;
            else
                Setup[10] = 0;
            HotKeysOff = !Setup[10];
            if (VarFlag4) {
                if (KeyScan == 15 && ButtonCount) {
                    bioskey(0);
                    if (ShiftState & 3)
                        FocusOff(1);
                    else
                        FocusOff(0);
                    goto pointer;
                }
                if (KeyScan == 28 && ButtonCount && ButtonFocus) {
                    bioskey(0);
                    ClickButton(FocusShown, 0);
                    goto pointer;
                }
                if (KeyCode == 27 && ButtonCount && ButtonFocus) {
                    bioskey(0);
                    FocusOn();
                    goto pointer;
                }
            }

            if (Doorway) {
                if (Keyboard101 && !TerminalFlag) {
                    regs.h.ah = 16;
                    int86(0x16, &regs, &regs);
                    if (regs.h.ah == 131 && ShiftState && (ShiftState & 8))
                        ToggleDoorway();
                    else if (regs.h.al == 224) {
                        if (regs.h.ah == 0)
                            SEND(regs.h.al);
                        else {
                            SEND(0);
                            SEND(224);
                            SEND(regs.h.ah);
                        }
                    } else if (regs.h.al)
                        SEND(regs.h.al);
                    else {
                        SEND(0);
                        SEND(regs.h.ah);
                    }
                } else {
                    KeyScan = ((KeyCode = bioskey(0)) & 0xff00) >> 8;
                    KeyCode = KeyCode & 255;
                    if (KeyScan == 131 && ShiftState && (ShiftState & 8))
                        ToggleDoorway();
                    else if (KeyCode == 224) {
                        if (!KeyScan)
                            SEND(KeyCode);
                        else {
                            SEND(0);
                            SEND(224);
                            SEND(KeyScan);
                        }
                    } else if (KeyCode)
                        SEND(KeyCode);
                    else {
                        SEND(0);
                        SEND(KeyScan);
                    }
                }
            } else {
                KeyCode = bioskey(0);
                ch = KeyCode & 255;
                if (ch >= '0' && ch <= '9' && KeyScan > 11)
                    SpecialKey = 1;
                else {
                    KeyScan = (KeyCode >> 8) & 255;
                    SpecialKey = 0;
                    if (Vt102) {
                        for (i = 0; i < 64; i++) {
                            if (KEY_FOUND(i)) {
                                SpecialKey = 0;
                                KeyHandlers[i][0]();
                                if (!SpecialKey)
                                    goto handled;
                            }
                        }
                        SpecialKey = 1;
                    }
                    name = TranslateKey(KeyCode, ShiftState);
                    if (name && (macro = FindMacro(name)) && macro->text) {
                        VarFlag = 0;
                        ExpandHost(macro->text, MACRO_BUF, 4095);
                        if (!!VarFlag)
                            goto poll;
                        SendHost(MACRO_BUF);
                        goto poll;
                    }
                }
                KeyCode = KeyCode & 255;
                if (!SpecialKey) {
                    for (i = 0; i < 64; i++) {
                        if (KEY_FOUND(i)) {
                            SpecialKey = 0;
                            KeyHandlers[i][0]();
                            if (!SpecialKey) {
handled:
                                SpecialKey = 0;
                                goto poll;
                            }
                        }
                    }
                }
                if (KeyCode > 0) {
                    if ((button = FindHotKey(KeyCode)) >= 0 && Setup[10]) {
                        ClickButton(button, 0);
                        goto pointer;
                    } else {
                        if (ButtonAt(-1)) {
                            SuspendMouse();
                            InvertGroup(-1);
                        }
                        FocusOn();
                        SendChar(KeyCode);
                    }
                }
            }
pointer:
            MouseDelay = 0;
            PollMouse();
        }
    } while (!LeaveTerminal && MouseAction());
}
