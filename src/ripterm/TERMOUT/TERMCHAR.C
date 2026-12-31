/* Handle display controls and printable characters. */

#include <string.h>

typedef struct {
    int pad[3];
    int bg;
} AnsiRec;

extern char far *EscapeText;
extern char Vt102;
extern char CursorCol;
extern char CursorRow;
extern char TextTop;
extern char TextCols;
extern char TextRows;
extern char ScrollBottom;
extern char AddCrLf;
extern char CaretEnabled;
extern char ActiveCharset;
extern int AnsiDisabled;
extern int ExtendedCode;
extern int StatusVisible;
extern AnsiRec far *AnsiState;
extern int MaxY;

int far NextTab(void);
int far RowPixels(int row);
int far CellHeight(void);
int far ReadEscape(char far *text);
void far NewHistoryLine(void);
void far LastHistoryLine(void);
void far AddHistoryText(int ch);
void far ScrollUp(int color);
void far TermBell(void);
void far TextWindow(int mode, int clear);
void far SuspendMouse(void);
void far ShowCaret(void);
void far HideCaret(void);

void far CaptureChar(int ch) {}
void far DrawChar(unsigned char ch) {}

void far TermChar(unsigned char ch)
{
    char tmp[2];
    int bottom;
    int col;

    SuspendMouse();
    if (StatusVisible &&
        RowPixels(ScrollBottom) + CellHeight() - 1 >= MaxY - 13) {
        bottom = (ScrollBottom - 1 < 1) ? 1 : ScrollBottom - 1;
    } else {
        bottom = ScrollBottom;
    }
    if (EscapeText[0] != 0) {
        tmp[0] = ch;
        tmp[1] = 0;
        __strcat__(EscapeText, tmp);
        if (ReadEscape(EscapeText))
            EscapeText[0] = 0;
        return;
    }
    if (TextCols <= 0 || TextRows <= 0) {
        CaptureChar(ch);
        AddHistoryText(ch);
        return;
    }
    if (ExtendedCode || ch < 7 || (ch == 0x1b && AnsiDisabled) ||
        (ch > 0x0f && ch != 0x1b)) {
        CaptureChar(ch);
        AddHistoryText(ch);
        EscapeText[0] = 0;
        DrawChar(ch);
        return;
    }
    if (ch == 0x1b) {
        EscapeText[0] = 0x1b;
        EscapeText[1] = 0;
        return;
    }
    if (ch == 0x0a || ch == 0x0b) {
        EscapeText[0] = 0;
        HideCaret();
        CursorRow++;
        if (CursorRow + TextTop == bottom + 1) {
            ScrollUp(AnsiState->bg);
            CursorRow--;
        }
        ShowCaret();
        return;
    }
    if (ch == 0x0d) {
        EscapeText[0] = 0;
        HideCaret();
        CursorCol = 0;
        CaptureChar(0x0a);
        NewHistoryLine();
        if (AddCrLf) {
            CursorRow++;
            if (CursorRow + TextTop == bottom + 1) {
                ScrollUp(AnsiState->bg);
                CursorRow--;
            }
        }
        ShowCaret();
        return;
    }
    if (ch == 8) {
        if (Vt102) {
            if (CursorCol > 0) {
                HideCaret();
                CursorCol--;
                ShowCaret();
            }
            return;
        }
        EscapeText[0] = 0;
        LastHistoryLine();
        if (CursorCol > 0) {
            HideCaret();
            CaretEnabled = 0;
            CursorCol--;
            DrawChar(' ');
            HideCaret();
            CursorCol--;
            CaretEnabled = 1;
            ShowCaret();
        }
        return;
    }
    if (ch == 7) {
        EscapeText[0] = 0;
        TermBell();
        return;
    }
    if (ch == 9) {
        if ((bottom = NextTab()) > CursorCol) {
            HideCaret();
            for (col = CursorCol; col < bottom; col++)
                CursorCol++;
            ShowCaret();
        }
        return;
    }
    if (ch == 0x0c) {
        EscapeText[0] = 0;
        HideCaret();
        CaretEnabled = 0;
        TextWindow(0, 1);
        CursorCol = 0;
        CursorRow = 0;
        CaretEnabled = 1;
        ShowCaret();
        NewHistoryLine();
        return;
    }
    if (ch == 0x0e && Vt102) {
        ActiveCharset = 0;
        return;
    }
    if (ch == 0x0f && Vt102) {
        ActiveCharset = 1;
    }
}
