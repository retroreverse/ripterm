/* Expand a host name or carry out a terminal command. */

#include <time.h>

typedef struct {
    char far *name;
    int code;
} HostName;

typedef struct {
    char driver[106];
    void(far *pause)();
} Port;

extern HostName HostNames[];
extern int ComPort, ComPortSeg;
extern int ClipImage, ClipSegment;
extern int ClipReady, ClipWidth, ClipHeight, CaretImage, StatusVisible;
extern int far *Setup, far *AnsiState;
extern char StatusFlag, Doorway, DataSecurity, Vt102, FieldSelectOff;
extern char CursorCol, CursorRow, TextLeft, TextRight, TextTop, TextBottom;
extern char TextCols, TextRows, ScrollTop, ScrollBottom, AutoWrap;
extern char FontNumber, HostNameEnd, ButtonFocus, VarFlag4, InTextWindow;
extern char VarFlag;
extern char ButtonImagePart6[];
extern char VarFlag5[];
extern char DateFmtd[];
extern char VarTxtEnterData[];
extern char VarTxtNone[];
extern char ExpandVarTable[];
extern char DateFmty[];
extern char ExpandVarTable2[];
extern char DateFmtS[];
extern char VarTxtRipscrip015410[];
extern char DateFmts2[];
extern char VarTxtYes[];
extern char VarTxtNo[];
extern char VarFmt02D[];
extern char VarFmt04D[];
extern char ExpandVarTable3[];
extern char DateFmtc[];
extern char VarFmt02D02DCCC[];
extern char VarFmt04D04DCCC[];
extern char DateFmtA[];
extern char VarFmt02D02D[];
extern char VarFmt04D04D[];
extern char DateFmta2[];
extern char DateFmtB[];
extern char DateFmtH[];
extern char DateFmtI[];
extern char DateFmtj[];
extern char DateFmtm[];
extern char DateFmtM2[];
extern char DateFmtp[];
extern char DateFmtU[];
extern char DateFmtw[];
extern char DateFmtW2[];
extern char DateFmtY2[];
extern char DateFmtZ[];
extern char VarTxtNone2[];
extern char VarTxtRiptermSav[];
extern char VarFmtRiptermCSav[];
extern char VarFmtS[];
extern char ExpandVarBuf[];
extern int far ShowStatus();
extern int far HideStatus();
extern int far ResetAnsi();
extern int far KeyClick();
extern int far WarningBell();
extern int far Thump();
extern int far RingBell();
extern int far Trill();
extern int far ToneDown();
extern int far ToneUp();
extern int far FocusOn();
extern int far ResetScreen();
extern int far TextWindow();
extern int far ClearGraphics();
extern int far SuspendMouse();
extern int far ResumeMouse();
extern int far BlinkCaret();
extern int far HideCaret();
extern int far FreeRipFields();
extern int far GetMouse();
extern int far SetShift();
extern int far ClearShift();
extern int far Prompt();
extern int far RunApp();
extern int far SaveFields();
extern int far LoadFields();
extern int far putimage();
extern int far sprintf();
extern int far strcpy();
extern int far stricmp();
extern int far strlen();
int far MouseColumn() {}
int far MouseRow() {}
char far *ReadVar() {}
int far PushWindow() {}
int far PopWindow() {}
int far SaveClipboard() {}
int far LoadClipboard() {}
int far SaveTextState() {}
int far RestoreTextState() {}

#define PAUSE(n) ((*(Port far **)&ComPort)->pause(ComPort, ComPortSeg, n))
#define DOWN(mask) ((buttons & (mask)) ? '1' : '0')

char far *ExpandVar(char far *name)
{
    int active, i;
    HostName far *entry;
    struct tm far *clock;
    time_t now;
    int x, y;
    char far *value;
    char reply[62];
    int buttons;

    ExpandVarBuf[0] = 0;
    if (!name || !*name)
        return ExpandVarBuf;
    active = TextCols > 0 && TextRows > 0 ? 1 : 0;
    entry = 0;
    for (i = 0; i < 103; i++) {
        if (!stricmp(name, HostNames[i].name)) {
            entry = &HostNames[i];
            break;
        }
    }
    if (!entry) {
        if (value = ReadVar(name)) {
            if (DataSecurity != 0) {
                strcpy(reply, value);
                sprintf(ExpandVarBuf, VarTxtEnterData, name);
                if (!Prompt(20, 20, reply, 60, ExpandVarBuf,
                            (unsigned)ButtonImagePart6)) {
                    VarFlag = 1;
                    sprintf(ExpandVarBuf, VarTxtNone, name);
                } else
                    strcpy(ExpandVarBuf, reply);
            } else
                return value;
        } else {
            sprintf(ExpandVarBuf, VarTxtEnterData, name);
            reply[0] = 0;
            if (!Prompt(20, 20, reply, 60, ExpandVarBuf,
                        (unsigned)ButtonImagePart6)) {
                VarFlag = 1;
                sprintf(ExpandVarBuf, VarTxtNone, name);
            } else
                strcpy(ExpandVarBuf, reply);
        }
    } else {
        tzset();
        time(&now);
        clock = localtime(&now);
        buttons = GetMouse(&x, &y);
        ExpandVarBuf[0] = 0;
        switch (entry->code) {
        case 0:
            strftime(ExpandVarBuf, 79, ExpandVarTable, clock);
            break;
        case 1:
            strftime(ExpandVarBuf, 79, ExpandVarTable2, clock);
            break;
        case 2:
            strcpy(ExpandVarBuf, VarTxtRipscrip015410);
            break;
        case 3:
            sprintf(ExpandVarBuf, DateFmts2,
                    StatusVisible ? VarTxtYes : VarTxtNo);
            break;
        case 4:
            if (InTextWindow != 0)
                sprintf(ExpandVarBuf, VarFmt02D, MouseColumn(x));
            else
                sprintf(ExpandVarBuf, VarFmt04D, x);
            break;
        case 5:
            if (InTextWindow != 0)
                sprintf(ExpandVarBuf, VarFmt02D, MouseRow(y));
            else
                sprintf(ExpandVarBuf, VarFmt04D, y);
            break;
        case 6:
            sprintf(ExpandVarBuf, ExpandVarTable3, DOWN(1), DOWN(4), DOWN(2));
            break;
        case 7:
            if (InTextWindow != 0)
                sprintf(ExpandVarBuf, VarFmt02D02DCCC, MouseColumn(x),
                        MouseRow(y), DOWN(1), DOWN(4), DOWN(2));
            else
                sprintf(ExpandVarBuf, VarFmt04D04DCCC, x, y, DOWN(1), DOWN(4),
                        DOWN(2));
            break;
        case 8:
            if (StatusFlag != 0)
                strcpy(ExpandVarBuf, VarTxtYes);
            else
                strcpy(ExpandVarBuf, VarTxtNo);
            break;
        case 9:
            strftime(ExpandVarBuf, 79, DateFmtA, clock);
            break;
        case 10:
            if (InTextWindow != 0)
                sprintf(ExpandVarBuf, VarFmt02D02D, MouseColumn(x),
                        MouseRow(y));
            else
                sprintf(ExpandVarBuf, VarFmt04D04D, x, y);
            break;
        case 11:
            strftime(ExpandVarBuf, 79, DateFmta2, clock);
            break;
        case 12:
            strftime(ExpandVarBuf, 79, DateFmtB, clock);
            break;
        case 13:
            strftime(ExpandVarBuf, 79, DateFmtc, clock);
            break;
        case 14:
            strftime(ExpandVarBuf, 79, DateFmtd, clock);
            break;
        case 15:
            strftime(ExpandVarBuf, 79, DateFmtH, clock);
            break;
        case 16:
            strftime(ExpandVarBuf, 79, DateFmtI, clock);
            break;
        case 17:
            strftime(ExpandVarBuf, 79, DateFmtj, clock);
            break;
        case 18:
            strftime(ExpandVarBuf, 79, DateFmtm, clock);
            break;
        case 19:
            strftime(ExpandVarBuf, 79, DateFmtM2, clock);
            break;
        case 20:
            strftime(ExpandVarBuf, 79, DateFmtp, clock);
            break;
        case 21:
            strftime(ExpandVarBuf, 79, DateFmtS, clock);
            break;
        case 22:
            strftime(ExpandVarBuf, 79, DateFmtU, clock);
            break;
        case 23:
            strftime(ExpandVarBuf, 79, DateFmtw, clock);
            break;
        case 24:
            strftime(ExpandVarBuf, 79, DateFmtW2, clock);
            break;
        case 25:
            strftime(ExpandVarBuf, 79, DateFmty, clock);
            break;
        case 26:
            strftime(ExpandVarBuf, 79, DateFmtY2, clock);
            break;
        case 27:
            strftime(ExpandVarBuf, 79, DateFmtZ, clock);
            if (!strlen(ExpandVarBuf))
                strcpy(ExpandVarBuf, VarTxtNone2);
            break;
        case 28:
            if (!HostNameEnd) {
                ShowStatus();
                strcpy(ExpandVarBuf, VarFlag5);
            }
            break;
        case 29:
            if (!HostNameEnd) {
                HideStatus();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 30:
            if (!HostNameEnd) {
                ClearGraphics();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 31:
            if (!HostNameEnd) {
                ResetAnsi();
                TextWindow(0, 1);
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 32:
            if (!HostNameEnd) {
                FreeRipFields();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 33:
            if (!HostNameEnd) {
                WarningBell();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 34:
            if (!HostNameEnd) {
                Thump();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 35:
            if (!HostNameEnd) {
                Trill();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 36:
            if (!HostNameEnd) {
                HideCaret();
                TextLeft = 0;
                TextTop = 0;
                ScrollTop = 0;
                TextRight = 0;
                TextBottom = 0;
                ScrollBottom = 0;
                AutoWrap = 0;
                TextCols = 0;
                TextRows = 0;
                CursorCol = 0;
                CursorRow = 0;
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 37:
            if (!HostNameEnd) {
                if (!ClipReady)
                    KeyClick();
                else {
                    SuspendMouse();
                    putimage(ClipWidth, ClipHeight, ClipImage, ClipSegment, 0);
                    ResumeMouse();
                }
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 38:
            if (!HostNameEnd) {
                PAUSE(1);
                LoadFields();
                PAUSE(0);
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 39:
            if (!HostNameEnd) {
                PAUSE(1);
                SaveFields();
                PAUSE(0);
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 40:
            if (!HostNameEnd) {
                HideCaret();
                AnsiState[8] = 1;
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 41:
            if (!HostNameEnd) {
                AnsiState[8] = 0;
                BlinkCaret();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 42:
            if (!HostNameEnd) {
                SaveTextState();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 43:
            if (!HostNameEnd) {
                RestoreTextState();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 44:
            if (!HostNameEnd) {
                SaveClipboard();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 45:
            if (!HostNameEnd) {
                LoadClipboard();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 46:
            if (!HostNameEnd) {
                Vt102 = 1;
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 47:
            if (!HostNameEnd) {
                Vt102 = 0;
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 48:
            if (!HostNameEnd) {
                Doorway = 1;
                Setup[16] = 1;
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 49:
            if (!HostNameEnd) {
                Doorway = 0;
                Setup[16] = 0;
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 50:
            if (!HostNameEnd) {
                PushWindow(VarTxtRiptermSav);
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 51:
            if (!HostNameEnd) {
                PopWindow(VarTxtRiptermSav, 0);
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
        case 58:
        case 59:
        case 60:
        case 61:
            if (!HostNameEnd) {
                sprintf(reply, VarFmtRiptermCSav, entry->code - 4);
                PushWindow(reply);
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
        case 67:
        case 68:
        case 69:
        case 70:
        case 71:
            if (!HostNameEnd) {
                sprintf(reply, VarFmtRiptermCSav, entry->code - 14);
                PopWindow(reply, 1);
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 72:
            if (!HostNameEnd) {
                ClearShift(16);
                Setup[10] = 0;
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 73:
            if (!HostNameEnd) {
                SetShift(16);
                Setup[10] = 1;
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 74:
            if (!HostNameEnd) {
                if (ButtonFocus != 0)
                    FocusOn();
                VarFlag4 = 0;
                FieldSelectOff = 1;
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 75:
            if (!HostNameEnd) {
                FieldSelectOff = 0;
                VarFlag4 = 1;
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 76:
        case 77:
        case 78:
        case 79:
        case 80:
        case 81:
        case 82:
        case 83:
        case 84:
        case 85:
            if (!HostNameEnd) {
                RunApp(entry->code - 76);
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 86:
            sprintf(ExpandVarBuf, DateFmtd, TextRows);
            break;
        case 87:
            sprintf(ExpandVarBuf, DateFmtd, TextCols);
            break;
        case 88:
            sprintf(ExpandVarBuf, DateFmtd, active ? TextLeft : 0);
            break;
        case 89:
            sprintf(ExpandVarBuf, DateFmtd, active ? TextTop : 0);
            break;
        case 90:
            sprintf(ExpandVarBuf, DateFmtd, active ? TextRight : 0);
            break;
        case 91:
            sprintf(ExpandVarBuf, DateFmtd, active ? TextBottom : 0);
            break;
        case 92:
            sprintf(ExpandVarBuf, DateFmts2, active ? VarTxtYes : VarTxtNo);
            break;
        case 93:
            sprintf(ExpandVarBuf, DateFmtd, active ? CursorCol + 1 : 0);
            break;
        case 94:
            sprintf(ExpandVarBuf, DateFmtd, active ? CursorRow + 1 : 0);
            break;
        case 95:
            sprintf(ExpandVarBuf, DateFmts2,
                    CaretImage ? VarTxtYes : VarTxtNo);
            break;
        case 96:
            if (!HostNameEnd) {
                PAUSE(1);
                PushWindow(VarTxtRiptermSav);
                SaveClipboard();
                SaveFields();
                SaveTextState();
                PAUSE(0);
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 97:
            if (!HostNameEnd) {
                PAUSE(1);
                PopWindow(VarTxtRiptermSav, 0);
                LoadClipboard();
                LoadFields();
                RestoreTextState();
                PAUSE(0);
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 98:
            sprintf(ExpandVarBuf, DateFmtd, active ? FontNumber + 1 : 0);
            break;
        case 99:
            if (!HostNameEnd) {
                ResetScreen();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 100:
            if (!HostNameEnd) {
                RingBell();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 101:
            if (!HostNameEnd) {
                ToneDown();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        case 102:
            if (!HostNameEnd) {
                ToneUp();
                strcpy(ExpandVarBuf, VarFlag5);
            } else
                strcpy(ExpandVarBuf, VarFlag5);
            break;
        default:
            sprintf(ExpandVarBuf, VarFmtS, name);
        }
    }
    return ExpandVarBuf;
}
