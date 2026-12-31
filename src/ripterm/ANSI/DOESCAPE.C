/* Apply an ANSI command to the active text window. */

typedef struct {
    int col;  /* Column number */
    int row;  /* Row number */
    int fg;  /* Fg */
    int bg;  /* Bg */
    int blink;  /* Blink */
    int bold;  /* Bold */
    int underline;  /* Underline */
    int reverse;  /* Reverse */
    int spare;  /* Spare */
} AnsiRec;

typedef struct {
    int pad1[16];  /* Layout padding */
    int doorway;  /* Doorway */
    int pad2[5];  /* Layout padding */
    int printEcho;  /* Print echo */
} SetupRec;

extern int far *EscapeBuf;  /* Working buffer used by DoEscape */
extern char far *EscapeText;  /* Escape text shared across routines */
extern char Doorway;  /* Doorway shared across routines */
extern int DoEscapeValue;  /* Referenced by DoEscape */
extern int DoEscapeData;  /* Referenced by DoEscape */
extern SetupRec far *Setup;  /* Setup shared across routines */
extern char Vt102;  /* VT 102 shared across routines */
extern int PrinterPort;  /* Printer port shared across routines */
extern char CursorCol;  /* Cursor column shared across routines */
extern char CursorRow;  /* Cursor row shared across routines */
extern char WrapPending;  /* Wrap pending shared across routines */
extern char TextLeft;  /* Text left shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern char TextRows;  /* Text rows shared across routines */
extern char ScrollTop;  /* Scroll top shared across routines */
extern char ScrollBottom;  /* Scroll bottom shared across routines */
extern char AutoWrap;  /* Auto wrap shared across routines */
extern char RipDisabled;  /* RIP disabled shared across routines */
extern char CharsetG0;  /* Charset g0 shared across routines */
extern int PrintEcho;  /* Print echo shared across routines */
extern int PrintRemaining;  /* Print remaining shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern char AnsiParams[];  /* Referenced by DoEscape */
extern char AnsiColors[];  /* Referenced by DoEscape */
extern char RipId[];  /* Referenced by DoEscape */
extern char StatusReply[];  /* Referenced by DoEscape */
extern char CursorReply[];  /* Referenced by DoEscape */
extern char DeviceReply[];  /* Referenced by DoEscape */
extern char AnsiReply[];  /* Referenced by DoEscape */
extern char QueryReply[];  /* Referenced by DoEscape */
extern char TypeReply[];  /* Referenced by DoEscape */
extern char TabStops[];  /* Tab stops shared across routines */
extern AnsiRec AnsiSave;  /* Referenced by DoEscape */
extern AnsiRec far *AnsiState;  /* ANSI state shared across routines */
extern int EscapeLen;  /* Escape length shared across routines */
extern int EscapeIndex;  /* Shared by DoEscape and ReadEscape */
extern int MaxY;  /* Maximum y shared across routines */

void far bar(int left, int top, int right, int bottom);
char far PrevTab(void);
void far SendControl(char far *s);
int far RowPixels(int row);
int far CellHeight(void);
int far CellWidth(void);
int far ScreenX(int col, int left);
int far ScreenY(int row, int top);
void far BeginPaint(void);
void far EndPaint(void);
void far InsertChars(int n);
void far DeleteChars(int n);
void far InsertLines(int n);
void far DeleteLines(int n);
void far BrightInk(void);
void far ScrollUp(int bg);
void far ScrollDown(int bg);
void far TextWindow(int bg, int clear);
void far ShowCaret(void);
void far HideCaret(void);
void far movmem(void far *src, void far *dst, unsigned len);
void far setmem(void far *dst, unsigned len, char val);
int far sprintf(char far *dst, const char far *fmt, ...);

/* Local call target for BCC. The object joiner resolves DecodeAttr in its own module. */
void far DecodeAttr(void) {}
/* Local call target for BCC. The object joiner resolves ResetAnsi in its own module. */
void far ResetAnsi(void) {}
/* Local call target for BCC. The object joiner resolves EndEscape in its own module. */
void far EndEscape(int code) {}
/* Local call target for BCC. The object joiner resolves BackFill in its own module. */
void far BackFill(int color) {}
void far EraseScreen(void);
void far EraseLine(void);

/* Apply an ANSI command to the active text window. Uses RowPixels and ScrollDown. */
void far DoEscape(int mode)
{
    int savedCol;  /* Local copy of CursorCol */
    int savedRow;  /* Local copy of CursorRow */
    int savedBg;  /* Saved bg */
    char reply[80];  /* Passed to sprintf */
    int bottom;  /* Local copy of ScrollBottom */
    int idx;
    int val;  /* Passed to InsertChars */
    int top, bot;  /* Top, Local copy of TextRows */

    if (StatusVisible &&
        RowPixels(ScrollBottom) + CellHeight() - 1 >= MaxY - 13) {
        bottom = (ScrollBottom - 1 < 1) ? 1 : ScrollBottom - 1;
    } else {
        bottom = ScrollBottom;
    }
    if (mode == 0) {
        switch (EscapeIndex) {
        case '!':
            if (EscapeLen == 0) {
                SendControl(RipId);
                return;
            }
            if (EscapeLen == 1) {
                switch (EscapeBuf[0]) {
                case 0:
                    SendControl(RipId);
                    return;
                case 1:
                    RipDisabled = 0;
                    return;
                case 2:
                    RipDisabled = 1;
                    return;
                default:
                    EndEscape(10);
                    return;
                }
            }
            return;
        case '@':
            if (EscapeLen > 1) {
                EndEscape(11);
                return;
            }
            if (EscapeLen == 0)
                val = 1;
            else
                val = EscapeBuf[0];
            InsertChars(val);
            return;
        case 'P':
            if (EscapeLen == 2 && Doorway) {
                if (PrinterPort >= 1 && PrintEcho == 0) {
                    PrintEcho = 1;
                    Setup->printEcho = 1;
                    if (PrintRemaining == -1)
                        PrintRemaining = EscapeBuf[1];
                    else
                        PrintRemaining += EscapeBuf[1];
                }
                return;
            }
            if (EscapeLen > 1) {
                EndEscape(12);
                return;
            }
            if (EscapeLen == 0)
                val = 1;
            else
                val = EscapeBuf[0];
            DeleteChars(val);
            return;
        case 'L':
            if (EscapeLen > 1) {
                EndEscape(13);
                return;
            }
            if (EscapeLen == 0)
                val = 1;
            else
                val = EscapeBuf[0];
            InsertLines(val);
            return;
        case 'M':
            if (EscapeLen > 1) {
                EndEscape(14);
                return;
            }
            DeleteLines(EscapeLen == 0 ? 1 : EscapeBuf[0]);
            return;
        case 'A':
            if (EscapeLen == 0) {
                BeginPaint();
                if (CursorRow + TextTop < ScrollTop) {
                    if (--CursorRow < 0)
                        CursorRow = 0;
                } else {
                    if (--CursorRow + TextTop < ScrollTop)
                        CursorRow = ScrollTop - TextTop;
                }
                EndPaint();
                return;
            }
            if (EscapeLen == 1) {
                BeginPaint();
                if (CursorRow + TextTop < ScrollTop) {
                    if (--CursorRow < 0)
                        CursorRow = 0;
                } else {
                    CursorRow -= EscapeBuf[0];
                    if (CursorRow + TextTop < ScrollTop)
                        CursorRow = ScrollTop - TextTop;
                }
                EndPaint();
                return;
            }
            return;
        case 'B':
            if (EscapeLen == 0) {
                BeginPaint();
                if (CursorRow + TextTop > ScrollBottom) {
                    if (++CursorRow >= TextRows)
                        CursorRow = TextRows - 1;
                } else {
                    if (++CursorRow + TextTop > ScrollBottom)
                        CursorRow = ScrollBottom - TextTop;
                }
                if (StatusVisible &&
                    ScreenY(CursorRow, TextTop) + CellHeight() - 1 >=
                    MaxY - 13)
                    CursorRow--;
                EndPaint();
                return;
            }
            if (EscapeLen == 1) {
                BeginPaint();
                if (CursorRow + TextTop > ScrollBottom) {
                    CursorRow += EscapeBuf[0];
                    if (CursorRow >= TextRows)
                        CursorRow = TextRows - 1;
                } else {
                    CursorRow += EscapeBuf[0];
                    if (CursorRow + TextTop > ScrollBottom)
                        CursorRow = ScrollBottom - TextTop;
                }
                EndPaint();
                return;
            }
            return;
        case 'D':
            if (EscapeLen == 0) {
                BeginPaint();
                if (--CursorCol < 0)
                    CursorCol = 0;
                EndPaint();
                return;
            }
            if (EscapeLen == 1) {
                BeginPaint();
                if (CursorCol - EscapeBuf[0] < 0)
                    CursorCol = 0;
                else
                    CursorCol -= EscapeBuf[0];
                EndPaint();
                return;
            }
            return;
        case 'C':
            if (EscapeLen == 0) {
                BeginPaint();
                if (++CursorCol >= TextCols)
                    CursorCol = TextCols - 1;
                EndPaint();
                return;
            }
            if (EscapeLen == 1) {
                BeginPaint();
                if (CursorCol + EscapeBuf[0] >= TextCols)
                    CursorCol = TextCols - 1;
                else
                    CursorCol += EscapeBuf[0];
                EndPaint();
                return;
            }
            return;
        case 'Z':
            if (EscapeLen == 0)
                val = 1;
            else
                val = EscapeBuf[0];
            HideCaret();
            for (idx = 0; idx < val; idx++)
                CursorCol = PrevTab();
            ShowCaret();
            return;
        case 'm':
            if (EscapeLen == 0) {
                AnsiState->fg = 7;
                AnsiState->bg = 0;
                AnsiState->blink = 0;
                AnsiState->bold = 0;
                AnsiState->underline = 0;
                AnsiState->reverse = 0;
                DecodeAttr();
                BrightInk();
                return;
            }
            idx = 0;
            goto attr_check;
            for (;;) {
                val = EscapeBuf[idx];
                if (val >= 30 && val <= 37) {
                    AnsiState->fg = AnsiColors[val];
                } else if (val >= 40 && val <= 47) {
                    AnsiState->bg = AnsiParams[val];
                } else {
                    switch (val) {
                    case 0:
                        AnsiState->fg = 7;
                        AnsiState->bg = 0;
                        AnsiState->blink = 0;
                        AnsiState->bold = 0;
                        AnsiState->underline = 0;
                        AnsiState->reverse = 0;
                        break;
                    case 1:
                        AnsiState->bold = 1;
                        break;
                    case 4:
                        AnsiState->underline = 1;
                        break;
                    case 5:
                        AnsiState->blink = 1;
                        break;
                    case 7:
                        AnsiState->reverse = 1;
                        AnsiState->fg = 0;
                        AnsiState->bg = 7;
                        break;
                    }
                }
                idx++;
attr_check:
                if (idx >= EscapeLen)
                    break;
            }
            DecodeAttr();
            BrightInk();
            return;
        case 'J':
            if (EscapeLen == 0) {
                EraseScreen();
                return;
            }
            if (EscapeLen == 1) {
                switch (EscapeBuf[0]) {
                case 0:
                    EraseScreen();
                    return;
                case 1:
                    EraseLine();
                    return;
                case 2:
                    BeginPaint();
                    EscapeText[0] = 0;
                    movmem(AnsiState, &AnsiSave, 18);
                    if (Vt102) {
                        savedBg = AnsiState->bg;
                        savedCol = CursorCol;
                        savedRow = CursorRow;
                        TextWindow(0, 0);
                        CursorCol = savedCol;
                        CursorRow = savedRow;
                        AnsiState->bg = savedBg;
                    } else {
                        TextWindow(AnsiState->bg, 0);
                        CursorCol = 0;
                        CursorRow = 0;
                    }
                    movmem(&AnsiSave, AnsiState, 18);
                    DecodeAttr();
                    EndPaint();
                    return;
                }
            }
            return;
        case 'K':
            if (EscapeLen == 0) {
                BeginPaint();
                BackFill(AnsiState->bg);
                bar(ScreenX(CursorCol, TextLeft),
                    ScreenY(CursorRow, TextTop),
                    ScreenX(TextCols - 1, TextLeft) + CellWidth() - 1,
                    ScreenY(CursorRow, TextTop) + CellHeight() - 1);
                EndPaint();
                return;
            }
            if (EscapeLen == 1) {
                switch (EscapeBuf[0]) {
                case 0:
                    BeginPaint();
                    BackFill(AnsiState->bg);
                    bar(ScreenX(CursorCol, TextLeft),
                        ScreenY(CursorRow, TextTop),
                        ScreenX(TextCols - 1, TextLeft) + CellWidth() - 1,
                        ScreenY(CursorRow, TextTop) + CellHeight() - 1);
                    EndPaint();
                    return;
                case 1:
                    BeginPaint();
                    BackFill(AnsiState->bg);
                    bar(ScreenX(0, TextLeft),
                        ScreenY(CursorRow, TextTop),
                        ScreenX(CursorCol, TextLeft) + CellWidth() - 1,
                        ScreenY(CursorRow, TextTop) + CellHeight() - 1);
                    EndPaint();
                    return;
                case 2:
                    BeginPaint();
                    BackFill(AnsiState->bg);
                    bar(ScreenX(0, TextLeft),
                        ScreenY(CursorRow, TextTop),
                        ScreenX(TextCols - 1, TextLeft) + CellWidth() - 1,
                        ScreenY(CursorRow, TextTop) + CellHeight() - 1);
                    EndPaint();
                    return;
                }
            }
            return;
        case 'g':
            if (EscapeLen == 0) {
                if (CursorCol < 100)
                    TabStops[CursorCol] = 0;
                return;
            }
            if (EscapeLen == 1) {
                switch (EscapeBuf[0]) {
                case 0:
                    if (CursorCol < 100)
                        TabStops[CursorCol] = 0;
                    return;
                case 3:
                    setmem(TabStops, 100, 0);
                    return;
                }
            }
            return;
        case 'H':
        case 'f':
            if (EscapeLen == 0) {
                BeginPaint();
                CursorCol = 0;
                CursorRow = 0;
                EndPaint();
                return;
            }
            if (EscapeLen == 1) {
                BeginPaint();
                CursorRow = EscapeBuf[0] - 1;
                CursorCol = 0;
                if (CursorRow < 0)
                    CursorRow = 0;
                else if (CursorRow >= TextRows)
                    CursorRow = TextRows - 1;
                EndPaint();
                return;
            }
            if (EscapeLen == 2) {
                BeginPaint();
                CursorCol = EscapeBuf[1] - 1;
                if (CursorCol < 0)
                    CursorCol = 0;
                else if (CursorCol >= TextCols)
                    CursorCol = TextCols - 1;
                if (EscapeBuf[0] > 0) {
                    CursorRow = EscapeBuf[0] - 1;
                    if (CursorRow < 0)
                        CursorRow = 0;
                    else if (CursorRow >= TextRows)
                        CursorRow = TextRows - 1;
                } else {
                    CursorRow = 0;
                }
                EndPaint();
                return;
            }
            return;
        case 's':
            if (EscapeLen == 0) {
                AnsiState->col = CursorCol;
                AnsiState->row = CursorRow;
                return;
            }
            return;
        case 'u':
            if (EscapeLen == 0) {
                BeginPaint();
                CursorCol = AnsiState->col;
                CursorRow = AnsiState->row;
                if (CursorCol < 0)
                    CursorCol = 0;
                else if (CursorCol >= TextCols)
                    CursorCol = TextCols - 1;
                if (CursorRow < 0)
                    CursorRow = 0;
                else if (CursorRow >= TextRows)
                    CursorRow = TextRows - 1;
                EndPaint();
                return;
            }
            return;
        case 'n':
            if (EscapeLen == 0) {
                val = 0;
                return;
            }
            if (EscapeLen == 1) {
                switch (EscapeBuf[0]) {
                case 5:
                    SendControl(StatusReply);
                    return;
                case 6:
                    sprintf(reply, CursorReply, CursorRow + 1, CursorCol + 1);
                    SendControl(reply);
                    return;
                }
                return;
            }
            break;
        case 'c':
            if (EscapeLen == 0 || EscapeBuf[0] == 0) {
                if (PrinterPort >= 1)
                    SendControl(DeviceReply);
                else
                    SendControl(AnsiReply);
                return;
            }
            return;
        case 'r':
            BeginPaint();
            if (EscapeLen == 0) {
                top = 1;
                bot = 24;
            } else if (EscapeLen == 1) {
                top = EscapeBuf[0];
                bot = 24;
            } else {
                top = EscapeBuf[0];
                bot = EscapeBuf[1];
            }
            if (top < 1)
                top = 1;
            if (bot >= TextRows)
                bot = TextRows;
            if (bot < top)
                top = bot;
            ScrollTop = TextTop + top - 1;
            ScrollBottom = TextTop + bot - 1;
            EscapeText[0] = 0;
            CursorCol = 0;
            CursorRow = 0;
            EndPaint();
            return;
        case 'S':
            BeginPaint();
            if (Vt102)
                ScrollUp(0);
            else
                ScrollUp(AnsiState->bg);
            EndPaint();
            return;
        default:
            EndEscape(6);
            return;
        }
    } else if (mode == 1) {
        switch (EscapeIndex) {
        case 'l':
            if (EscapeLen != 1) {
                EndEscape(0);
                return;
            }
            val = EscapeBuf[0];
            if (val == 6) {
                WrapPending = 0;
                return;
            }
            if (val == 7) {
                AutoWrap = 0;
                return;
            }
            EndEscape(1);
            return;
        case 'n':
            if (EscapeLen != 1) {
                EndEscape(9);
                return;
            }
            switch (EscapeBuf[0]) {
            case 15:
                SendControl(QueryReply);
                return;
            }
            return;
        case 'h':
            if (EscapeLen != 1) {
                EndEscape(3);
                return;
            }
            val = EscapeBuf[0];
            if (val == 7) {
                AutoWrap = 1;
                return;
            }
            EndEscape(4);
            return;
        }
    } else if (mode == 2) {
        switch (EscapeIndex) {
        case '7':
            movmem(AnsiState, &DoEscapeValue, 18);
            DoEscapeValue = CursorCol;
            DoEscapeData = CursorRow;
            return;
        case '8':
            BeginPaint();
            if (DoEscapeValue == -1) {
                CursorCol = 0;
                CursorRow = 0;
            } else {
                movmem(&DoEscapeValue, AnsiState, 18);
                CursorCol = DoEscapeValue;
                CursorRow = DoEscapeData;
                if ((char)DoEscapeValue >= TextCols)
                    CursorCol = TextCols - 1;
                if (CursorRow >= TextRows)
                    CursorRow = TextRows - 1;
                if (CursorCol < 0)
                    CursorCol = 0;
                if (CursorRow < 0)
                    CursorRow = 0;
                DecodeAttr();
            }
            EndPaint();
            return;
        case 'c':
            ResetAnsi();
            TextWindow(0, 1);
            return;
        case 'Z':
            SendControl(TypeReply);
            return;
        case 'D':
            BeginPaint();
            if (StatusVisible &&
                ScreenY(CursorRow + 1, TextTop) >= MaxY - 13) {
                if (Vt102)
                    ScrollUp(0);
                else
                    ScrollUp(AnsiState->bg);
            } else if (CursorRow + TextTop > bottom + 1) {
                if (++CursorRow >= TextRows)
                    CursorRow = TextRows - 1;
            } else {
                if (++CursorRow + TextTop == bottom + 1) {
                    if (Vt102)
                        ScrollUp(0);
                    else
                        ScrollUp(AnsiState->bg);
                    CursorRow--;
                }
            }
            EndPaint();
            return;
        case 'E':
            BeginPaint();
            if (StatusVisible &&
                ScreenY(CursorRow + 1, TextTop) + CellHeight() - 1 >=
                MaxY - 13) {
                if (Vt102)
                    ScrollUp(0);
                else
                    ScrollUp(AnsiState->bg);
            } else if (CursorRow + TextTop > ScrollBottom + 1) {
                if (++CursorRow >= TextRows)
                    CursorRow = TextRows - 1;
            } else {
                if (++CursorRow + TextTop >= ScrollBottom + 1) {
                    if (Vt102)
                        ScrollUp(0);
                    else
                        ScrollUp(AnsiState->bg);
                    CursorRow--;
                }
            }
            CursorCol = 0;
            EndPaint();
            return;
        case 'M':
            BeginPaint();
            if (CursorRow + TextTop < ScrollTop) {
                if (--CursorRow < 0)
                    CursorRow = 0;
            } else if (CursorRow + TextTop == ScrollTop) {
                if (Vt102)
                    ScrollDown(0);
                else
                    ScrollDown(AnsiState->bg);
                CursorRow = ScrollTop - TextTop;
            } else {
                if (--CursorRow < 0)
                    CursorRow = 0;
            }
            EndPaint();
            return;
        case 'H':
            if (CursorCol < 100)
                TabStops[CursorCol] = 1;
            return;
        default:
            EndEscape(8);
            return;
        }
    } else if (mode == 3) {
        switch (EscapeIndex) {
        case 'A':
            CharsetG0 = 1;
            return;
        case 'B':
            CharsetG0 = 0;
            return;
        case '0':
            CharsetG0 = 2;
            return;
        default:
            EndEscape(20);
            return;
        }
    } else if (mode == 4) {
        switch (EscapeIndex) {
        case 'A':
            CharsetG0 = 1;
            return;
        case 'B':
            CharsetG0 = 0;
            return;
        case '0':
            CharsetG0 = 2;
            return;
        default:
            EndEscape(20);
            return;
        }
    } else if (mode == 5) {
        switch (EscapeIndex) {
        case 'h':
            if (EscapeLen != 1 || EscapeBuf[0] != 255) {
                EndEscape(51);
                return;
            }
            Doorway = 1;
            Setup->doorway = 1;
            return;
        case 'l':
            if (EscapeLen != 1 || EscapeBuf[0] != 255) {
                EndEscape(52);
                return;
            }
            Doorway = 0;
            Setup->doorway = 0;
            return;
        default:
            EndEscape(50);
            return;
        }
    }
}
