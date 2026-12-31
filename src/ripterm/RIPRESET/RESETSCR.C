/* Restore text and graphics defaults and discard active fields. */

#include <dos.h>

extern char CursorCol;
extern char CursorRow;
extern int GraphLeft;
extern int GraphTop;
extern int GraphRight;
extern int GraphBottom;
extern char TextLeft;
extern char TextRight;
extern char TextTop;
extern char TextBottom;
extern char TextCols;
extern char TextRows;
extern char ScrollTop;
extern char ScrollBottom;
extern char ResetScreenFlag[];
extern char ResetScreenData[];
extern char AutoWrap;
extern char FontNumber;
extern char ButtonFocus;
extern char RipDisabled;
extern unsigned GraphClick, GraphClickSeg;
extern unsigned TextClick, TextClickSeg;
extern char ActiveCharset;
extern char CharsetG0;
extern int CaretImage;
extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern int MaxY;
extern int MaxX;
extern int far clearviewport();
extern int far farfree();
extern int far setviewport();
extern int far DrawStatus();
extern int far BlinkCaret();
extern int far FreeRipFields();
extern int far ShowMouse();
extern int far HideMouse();

int far LoadPalette() { }
int far SelectFont() { }

void far ResetScreen(void)
{
    SelectFont();
    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
            (ViewBottom = MaxY), 1);
    }
    TextLeft = 0;
    TextTop = 0;
    ScrollTop = 0;
    ActiveCharset = 0;
    CharsetG0 = 0;
    TextRight = (ResetScreenFlag[FontNumber << 1]) - 1;
    TextBottom = ResetScreenData[FontNumber * 2] - 1;
    ScrollBottom = ResetScreenData[FontNumber * 2] - 1;
    TextCols = ResetScreenFlag[FontNumber << 1];
    TextRows = ResetScreenData[FontNumber << 1];
    GraphLeft = 0;
    GraphTop = 0;
    GraphRight = MaxX;
    GraphBottom = MaxY;
    ActiveCharset = 0;
    CursorCol = 0;
    CursorRow = 0;
    AutoWrap = 1;
    HideMouse();
    if (MK_FP(GraphClickSeg, GraphClick)) {
        farfree(MK_FP(GraphClickSeg, GraphClick));
    }
    if (MK_FP(TextClickSeg, TextClick)) {
        farfree(MK_FP(TextClickSeg, TextClick));
    }
    GraphClickSeg = 0;
    GraphClick = 0;
    TextClickSeg = 0;
    TextClick = 0;
    FreeRipFields();
    setviewport(0, 0, MaxX, MaxY, 1);
    clearviewport();
    CaretImage = 0;
    LoadPalette(0);
    BlinkCaret();
    DrawStatus();
    ButtonFocus = 0;
    RipDisabled = 1;
    ShowMouse();
}
