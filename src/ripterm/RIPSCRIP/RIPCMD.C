/* Parse and execute a RIPscrip graphics or terminal command. */

#include <dos.h>
#include <mem.h>
#include <stdlib.h>
#include <string.h>

#pragma option -a-

typedef struct {
    char pad[106];  /* Layout padding */
    void (far *pause)();  /* Pause callback */
} ComDevice;

typedef struct {
    int x1, y1, x2, y2;  /* Left coordinate, Top coordinate, Right coordinate, Bottom coordinate */
    int f08, f0a, f0c;  /* F 08, F0a, F0c */
    unsigned char f0e, f0f;  /* F0e, F0f */
    int f10;  /* F 10 */
    unsigned char f12;  /* F 12 */
    char far *cmd;  /* Command */
    long f17;  /* F 17 */
    int f1b, f1d, f1f, f21, f23;  /* F1b, F1d, F1f, F 21, F 23 */
    int f25, f27, f29, f2b, f2d, f2f, f31;  /* F 25, F 27, F 29, F2b, F2d, F2f, F 31 */
    long f33;  /* F 33 */
    int f37, f39;  /* F 37, F 39 */
    long f3b;  /* F3b */
    unsigned char f3f;  /* F3f */
    char rest[8];  /* Rest */
} RipButton;

#pragma option -a.

extern char ButtonFlag;  /* Shared by DrawButton and RipCommand */
extern char ButtonValue[];  /* Shared by DrawButton and RipCommand */
extern int far *RipArgs;  /* RIP arguments shared across routines */
extern char far *RipText;  /* RIP text shared across routines */
extern RipButton far *Buttons;  /* Buttons shared across routines */
extern ComDevice far *ComPort;  /* Com port shared across routines */
extern int PenColor, FillColor, FillStyle;  /* Used together in ApplyPen */
extern int TextFace, CharSize, TextDir, WriteMode;  /* Used together in ApplyPen */
extern int LineStyle, LineWidth, LineMask;  /* Used together in ApplyPen */
extern char FillPattern[];  /* Fill pattern shared across routines */
extern int RipArgCount, RipFile;  /* Used together in RipCommand */
extern char far *RipBuffer;  /* RIP buffer shared across routines */
extern char far *HostBuffer;  /* Host buffer shared across routines */
extern unsigned char ButtonCount;  /* Button count shared across routines */
extern char CursorCol, CursorRow;  /* Used together in CaretRect */
extern int GraphLeft, GraphTop, GraphRight, GraphBottom;  /* Used together in ClearTerminal */
extern char TextLeft, TextRight, TextTop, TextBottom;  /* Used together in BlinkCaret */
extern char TextCols, TextRows, ScrollTop, ScrollBottom;  /* Used together in DoEscape */
extern char AutoWrap, FontNumber;  /* Used together in DrawChar */
extern int RipCommandValue, RipCommandValue2;  /* Used together in RipCommand */
extern char GraphClick[], TextClick[];  /* Used together in MouseAction */
extern int ViewLeft, ViewTop, ViewRight, ViewBottom;  /* Used together in AutoZmodem */
extern char RipscripFmtCannotLoadFontD[], RipscripTxtCannotLoadDefault[];  /* Used together in RipCommand */
extern int far *WorkBuf;  /* Working buffer used by AboutPanel */
extern int SavedPalette[];  /* Saved palette shared across routines */
extern int far *AnsiState;  /* ANSI state shared across routines */
extern int CrtStatus, MaxY, MaxX;  /* Used together in RipCommand */

extern void far arc();
extern void far bar();
extern void far circle();
extern void far drawpoly();
extern void far ellipse();
extern void far WriteAttr();
extern void far UnquoteBars();
extern int far CellHeight();
extern int far CellWidth();
extern int far ScreenX();
extern int far ScreenY();
extern int far HasText();
extern void far ResetAnsi();
extern void far BackFill();
extern char far *far GetMemory();
extern void far ShiftWindow();
extern int far ReadFont();
extern void far DrawVector();
extern void far DrawButton();
extern void far AssignField();
extern void far LimitText();
extern void far ExpandHost();
extern void far HostCommand();
extern void far ParsePrompt();
extern int far ParseRip();
extern void far ClearRip();
extern void far ApplyPen();
extern void far ResetScreen();
extern void far TextWindow();
extern void far ClearGraphics();
extern void far PlayRip();
extern void far MeasureFace();
extern void far ResetMargins();
extern void far WrapText();
extern void far SuspendMouse();
extern void far PollMouse();
extern void far ShowCaret();
extern void far HideCaret();
extern void far FileQuery();
extern void far FontMetrics();
extern void far FreeRipFields();
extern void far WriteIcon();
extern void far CopyImage();
extern void far PasteImage();
extern void far ReadIcon();
extern void far SwapInt();
extern void far fillellipse();
extern void far fillpoly();
extern void far floodfill();
extern int far getpixel();
extern void far line();
extern void far moveto();
extern void far Message();
extern void far HostTransfer();
extern void far Quit();
extern void far outtextxy();
extern void far pieslice();
extern void far putpixel();
extern void far rectangle();
extern void far sector();
extern void far setcolor();
extern void far setfillpattern();
extern void far setfillstyle();
extern void far setlinestyle();
extern void far settextjustify();
extern void far settextstyle();
extern void far setviewport();
extern void far setwritemode();
extern int far textwidth();

/* Local call target for BCC. The object joiner resolves Polyline in its own module. */
void far Polyline() {}

#define HAS_VIEW (GraphRight || GraphBottom || GraphLeft || GraphTop)
#define SYNC_VIEW() \
    if (ViewBottom != GraphBottom || ViewTop != GraphTop || \
        ViewLeft != GraphLeft || ViewRight != GraphRight) \
        setviewport(ViewLeft = GraphLeft, ViewTop = GraphTop, \
                    ViewRight = GraphRight, ViewBottom = GraphBottom, 1)

/* Parse and execute a RIPscrip graphics or terminal command. */
void far RipCommand(void)
{
    int cmd;  /* Result from ParseRip */
    char far *src;  /* Local copy of RipBuffer */
    char far *mem;  /* Result from GetMemory */
    RipButton far *btn;  /* Btn */
    int i, n;

    if (*RipBuffer == '!' || *RipBuffer == 1 || *RipBuffer == 2)
        src = RipBuffer + 1;
    else
        src = RipBuffer;
    UnquoteBars(src);
    if ((cmd = ParseRip(src)) == -1)
        goto end_cmd;
    SuspendMouse();
    HideCaret();
    if (*RipText != 0) {
        int len = strlen(RipText);  /* Result from strlen */
        for (i = 0; i < len; i++) {
            if ((unsigned char)RipText[i] == 0xff)
                RipText[i] = '|';
        }
    }
    switch (cmd) {
    case 12:
        if (RipArgCount == 4) {
            GraphLeft = RipArgs[0];
            GraphTop = RipArgs[1];
            GraphRight = RipArgs[2];
            GraphBottom = RipArgs[3];
            if (GraphLeft > GraphRight)
                SwapInt(&GraphLeft, &GraphRight);
            if (GraphTop > GraphBottom)
                SwapInt(&GraphTop, &GraphBottom);
            if (GraphLeft > MaxX)
                GraphLeft = MaxX;
            if (GraphRight > MaxX)
                GraphRight = MaxX;
            if (GraphTop > MaxY)
                GraphTop = MaxY;
            if (GraphBottom > MaxY)
                GraphBottom = MaxY;
        }
        break;
    case 2:
        ClearGraphics();
        break;
    case 52:
        if (RipArgCount == 7 && HasText(RipText) && HAS_VIEW) {
            SYNC_VIEW();
            DrawButton(RipArgs, RipText, 1);
            ApplyPen();
        }
        break;
    case 50:
        if (RipArgCount == 5 && HAS_VIEW) {
            SYNC_VIEW();
            pieslice(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3],
                     RipArgs[4]);
        }
        break;
    case 51:
        if (RipArgCount == 6 && HAS_VIEW) {
            SYNC_VIEW();
            sector(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3],
                   RipArgs[4], RipArgs[5]);
        }
        break;
    case 48:
        if (RipArgCount == 9 && HAS_VIEW) {
            ComPort->pause(ComPort, 1);
            SYNC_VIEW();
            setwritemode(WriteMode);
            DrawVector(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3],
                       RipArgs[4], RipArgs[5], RipArgs[6], RipArgs[7],
                       RipArgs[8], PenColor);
            ComPort->pause(ComPort, 0);
        }
        break;
    case 34:
        if (RipArgCount == 9 && *RipText != 0 &&
            RipArgs[0] >= 0 && RipArgs[0] < 128 && HAS_VIEW) {
            mem = GetMemory(strlen(RipText) + 1);
            if (mem && ButtonCount < 128) {
                btn = &Buttons[ButtonCount];
                strcpy(mem, RipText);
                btn->x1 = GraphLeft + RipArgs[1];
                btn->y1 = GraphTop + RipArgs[2];
                btn->x2 = GraphLeft + RipArgs[3];
                btn->y2 = GraphTop + RipArgs[4];
                if (btn->x1 > GraphRight)
                    btn->x1 = GraphRight;
                if (btn->y1 > GraphBottom)
                    btn->y1 = GraphBottom;
                if (btn->x2 > GraphRight)
                    btn->x2 = GraphRight;
                if (btn->y2 > GraphBottom)
                    btn->y2 = GraphBottom;
                btn->f08 = 0;
                btn->f0a = RipArgs[5];
                btn->f0c = RipArgs[6];
                btn->cmd = mem;
                btn->f0f = 0;
                btn->f10 = 0;
                btn->f12 = 0;
                btn->f0e = 0;
                btn->f17 = 0L;
                btn->f1f = 0;
                btn->f21 = 0;
                btn->f23 = 0;
                btn->f29 = 0;
                btn->f2b = 0;
                btn->f2d = 0;
                btn->f2f = 0;
                btn->f31 = 0;
                btn->f33 = 0L;
                btn->f37 = 0;
                btn->f39 = 0;
                btn->f25 = 0;
                btn->f27 = 0;
                btn->f3b = 0L;
                btn->f1d = 0;
                btn->f3f = 0;
                ButtonCount++;
            }
        }
        break;
    case 28:
        if (RipArgCount == 2 && HAS_VIEW) {
            SYNC_VIEW();
            putpixel(RipArgs[0], RipArgs[1], PenColor);
        }
        break;
    case 37:
        if (RipArgCount == 5 && HAS_VIEW) {
            SYNC_VIEW();
            CopyImage(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3]);
        }
        break;
    case 38:
        if (RipArgCount == 4 && HAS_VIEW) {
            SYNC_VIEW();
            PasteImage(RipArgs[0], RipArgs[1], RipArgs[2]);
        }
        break;
    case 6:
        if (RipArgCount == 2 && HAS_VIEW) {
            SYNC_VIEW();
            moveto(RipArgs[0], RipArgs[1]);
            RipCommandValue = RipArgs[0];
            RipCommandValue2 = RipArgs[1];
        }
        break;
    case 8:
        if (HasText(RipText) && HAS_VIEW) {
            SYNC_VIEW();
            settextjustify(0, 2);
            settextstyle(TextFace, TextDir, CharSize);
            ExpandHost(RipText, HostBuffer, 1024);
            LimitText(HostBuffer, 1023);
            outtextxy(RipCommandValue, RipCommandValue2, HostBuffer);
            RipCommandValue += textwidth(HostBuffer);
        }
        break;
    case 30:
        if (HasText(RipText) && RipArgCount == 2 && HAS_VIEW) {
            SYNC_VIEW();
            settextjustify(0, 2);
            settextstyle(TextFace, TextDir, CharSize);
            ExpandHost(RipText, HostBuffer, 1024);
            LimitText(HostBuffer, 1023);
            outtextxy(RipArgs[0], RipArgs[1], HostBuffer);
            RipCommandValue = RipArgs[0] + textwidth(HostBuffer);
            RipCommandValue2 = RipArgs[1];
        }
        break;
    case 41:
        if (RipArgCount == 6 && HAS_VIEW)
            MeasureFace(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3]);
        break;
    case 42:
        if (HAS_VIEW)
            ResetMargins();
        break;
    case 43:
        if (HasText(RipText) && RipArgCount == 1 && HAS_VIEW) {
            SYNC_VIEW();
            settextstyle(TextFace, TextDir, CharSize);
            WrapText(RipText, RipArgs[0]);
        }
        break;
    case 13:
        if (RipArgCount == 4 && HAS_VIEW) {
            SYNC_VIEW();
            line(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3]);
        }
        break;
    case 14:
        if (RipArgCount == 4 && HAS_VIEW) {
            SYNC_VIEW();
            rectangle(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3]);
        }
        break;
    case 15:
        if (RipArgCount == 3 && HAS_VIEW) {
            SYNC_VIEW();
            circle(RipArgs[0], RipArgs[1], RipArgs[2]);
        }
        break;
    case 49:
        if (RipArgCount == 6 && HAS_VIEW) {
            SYNC_VIEW();
            ellipse(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3],
                    RipArgs[4], RipArgs[5]);
        }
        break;
    case 16:
        if (RipArgCount == 5 && HAS_VIEW) {
            SYNC_VIEW();
            arc(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3], RipArgs[4]);
        }
        break;
    case 17:
        if (RipArgCount == 6 && HAS_VIEW) {
            SYNC_VIEW();
            ellipse(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3],
                    RipArgs[4], RipArgs[5]);
        }
        break;
    case 4:
        if (RipArgCount == 1)
            setcolor(PenColor = RipArgs[0]);
        break;
    case 18:
    case 25:
        if (RipArgCount != 1 && (RipArgCount - 1) % 2 == 0 && HAS_VIEW) {
            mem = (char far *)WorkBuf;
            n = RipArgs[0] * 2;
            ((int far *)mem)[n] = RipArgs[1];
            ((int far *)mem)[n + 1] = RipArgs[2];
            for (i = 0; i < n; i++)
                ((int far *)mem)[i] = RipArgs[i + 1];
            n = RipArgs[0] + 1;
            SYNC_VIEW();
            if (cmd == 18)
                drawpoly(n, mem);
            else
                fillpoly(n, mem);
        }
        break;
    case 61:
        if (RipArgCount != 1 && (RipArgCount - 1) % 2 == 0 && HAS_VIEW) {
            SYNC_VIEW();
            Polyline(RipArgs[0], RipArgs);
        }
        break;
    case 19:
        if (RipArgCount == 4 && HAS_VIEW) {
            SYNC_VIEW();
            bar(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3]);
        }
        break;
    case 20:
        if (RipArgCount == 3 && HAS_VIEW) {
            ComPort->pause(ComPort, 1);
            SYNC_VIEW();
            if (getpixel(RipArgs[0], RipArgs[1]) != RipArgs[2])
                floodfill(RipArgs[0], RipArgs[1], RipArgs[2]);
            ComPort->pause(ComPort, 0);
        }
        break;
    case 22:
        if (RipArgCount == 4 && HAS_VIEW) {
            SYNC_VIEW();
            fillellipse(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3]);
        }
        break;
    case 33:
        if (RipArgCount == 6 && HasText(RipText) && HAS_VIEW) {
            SYNC_VIEW();
            ReadIcon(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3],
                     RipText);
        }
        break;
    case 11:
        if (RipArgCount == 6) {
            if (TextLeft == RipArgs[0] && TextTop == RipArgs[1] &&
                TextRight == RipArgs[2] && TextBottom == RipArgs[3] &&
                FontNumber == RipArgs[5]) {
                AutoWrap = RipArgs[4];
            } else {
                int font;  /* Font */
                HideCaret();
                TextLeft = RipArgs[0];
                ScrollTop = TextTop = RipArgs[1];
                TextRight = RipArgs[2];
                ScrollBottom = TextBottom = RipArgs[3];
                AutoWrap = RipArgs[4];
                font = RipArgs[5];
                if (TextLeft < 0)
                    TextLeft = 0;
                if (TextTop < 0)
                    TextTop = 0;
                TextCols = TextRight - TextLeft;
                TextCols = abs(TextCols) + 1;
                TextRows = TextBottom - TextTop;
                TextRows = abs(TextRows) + 1;
                CursorCol = 0;
                CursorRow = 0;
                if (TextLeft == 0 && TextRight == 0 &&
                    TextTop == 0 && TextBottom == 0) {
                    TextCols = 0;
                    TextRows = 0;
                }
                if (font >= 5)
                    font = 0;
                if (FontNumber != font) {
                    FontNumber = font;
                    ComPort->pause(ComPort, 1);
                    if (!ReadFont(FontNumber)) {
                        Message(-1, RipscripFmtCannotLoadFontD, FontNumber);
                        FontNumber = 0;
                        if (!ReadFont(FontNumber)) {
                            Message(-1, RipscripTxtCannotLoadDefault);
                            Quit(80);
                        }
                    }
                    FontMetrics();
                    ComPort->pause(ComPort, 0);
                }
            }
        }
        break;
    case 7:
        if (RipArgCount == 2 && TextCols != 0 && TextRows != 0) {
            CursorCol = RipArgs[0];
            CursorRow = RipArgs[1];
        }
        break;
    case 1:
        SuspendMouse();
        HideCaret();
        BackFill(AnsiState[3]);
        bar(ScreenX(CursorCol, TextLeft), ScreenY(CursorRow, TextTop),
            ScreenX(TextCols - 1, TextLeft) + CellWidth() - 1,
            ScreenY(CursorRow, TextTop) + CellHeight() - 1);
        ShowCaret();
        PollMouse();
        break;
    case 0:
        SuspendMouse();
        HideCaret();
        CursorCol = 0;
        CursorRow = 0;
        ShowCaret();
        PollMouse();
        break;
    case 3:
        ResetAnsi();
        TextWindow(0, 1);
        break;
    case 47:
        if (RipArgCount == 17) {
            setmem(ButtonValue, 28, 0);
            movmem(RipArgs, ButtonValue, 28);
            ButtonFlag = 1;
        }
        ApplyPen();
        break;
    case 26:
        if (RipArgCount == 3) {
            LineStyle = RipArgs[0];
            LineMask = RipArgs[1];
            LineWidth = RipArgs[2];
            setlinestyle(LineStyle, LineMask, LineWidth);
        }
        break;
    case 21:
        if (RipArgCount == 1 && RipArgs[0] >= 0 && RipArgs[0] <= 2) {
            WriteMode = RipArgs[0];
            setwritemode(WriteMode);
        }
        break;
    case 29:
        if (RipArgCount == 16) {
            n = 0;
            ComPort->pause(ComPort, 1);
            for (i = 0; i < 16; i++) {
                if (SavedPalette[i] != RipArgs[i]) {
                    WriteAttr(i, SavedPalette[i] = RipArgs[i]);
                    n = 1;
                }
            }
            if (n) {
                inportb(CrtStatus);
                outportb(0x3c0, 0x20);
                inportb(CrtStatus);
            }
            ComPort->pause(ComPort, 0);
        }
        break;
    case 58:
        if (RipArgCount == 2) {
            i = 0;
            ComPort->pause(ComPort, 1);
            if (SavedPalette[RipArgs[0]] != RipArgs[1]) {
                WriteAttr(RipArgs[0], SavedPalette[RipArgs[0]] = RipArgs[1]);
                i = 1;
            }
            if (i) {
                inportb(CrtStatus);
                outportb(0x3c0, 0x20);
                inportb(CrtStatus);
            }
            ComPort->pause(ComPort, 0);
        }
        break;
    case 9:
        if (RipArgCount == 5) {
            TextFace = RipArgs[0];
            TextDir = RipArgs[1];
            CharSize = RipArgs[2];
            ComPort->pause(ComPort, 1);
            settextstyle(TextFace, TextDir, CharSize);
            ComPort->pause(ComPort, 0);
        }
        break;
    case 23:
        if (RipArgCount == 2) {
            FillStyle = RipArgs[0];
            FillColor = RipArgs[1];
            setfillstyle(FillStyle, FillColor);
        }
        break;
    case 24:
        if (RipArgCount == 9) {
            for (i = 0; i < 8; i++)
                FillPattern[i] = RipArgs[i];
            FillStyle = 12;
            FillColor = RipArgs[8];
            setfillpattern(FillPattern, FillColor);
        }
        break;
    case 55:
        if (RipArgCount == 6)
            ShiftWindow(RipArgs[0], RipArgs[1], RipArgs[2], RipArgs[3],
                        RipArgs[4], RipArgs[5]);
        break;
    case 39:
        if (RipArgCount == 1 && HasText(RipText))
            WriteIcon(RipText);
        break;
    case 44:
        ResetAnsi();
        ResetScreen();
        break;
    case 40:
        FreeRipFields();
        break;
    case 54:
        if (RipArgCount == 2 && HasText(RipText)) {
            if (RipArgs[0] == 0)
                HostCommand(RipArgs, RipText);
            else if (RipArgs[0] == 1)
                AssignField(GraphClick, RipText);
            else if (RipArgs[0] == 2)
                AssignField(TextClick, RipText);
        }
        break;
    case 53:
        if (RipArgCount == 2 && HasText(RipText))
            ParsePrompt(RipArgs, RipText);
        break;
    case 57:
        if (RipArgCount == 2 && HasText(RipText))
            FileQuery(RipArgCount, RipArgs, RipText);
        break;
    case 59:
    case 60:
        if (RipArgCount == 4 && HasText(RipText)) {
            SuspendMouse();
            HideCaret();
            HostTransfer(RipArgs, RipText);
            ShowCaret();
            PollMouse();
        }
        break;
    case 56:
        if (RipArgCount == 4 && HasText(RipText)) {
            ComPort->pause(ComPort, 1);
            PlayRip(RipText, 0);
            ComPort->pause(ComPort, 0);
        }
        break;
    }
end_cmd:
    ClearRip();
    RipFile = 1;
}
