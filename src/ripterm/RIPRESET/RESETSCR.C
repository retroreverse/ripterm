/* Restore text and graphics defaults and discard active fields. */

#include <dos.h>

extern char CursorCol;  /* Cursor column shared across routines */
extern char CursorRow;  /* Cursor row shared across routines */
extern int GraphLeft;  /* Graph left shared across routines */
extern int GraphTop;  /* Graph top shared across routines */
extern int GraphRight;  /* Graph right shared across routines */
extern int GraphBottom;  /* Graph bottom shared across routines */
extern char TextLeft;  /* Text left shared across routines */
extern char TextRight;  /* Text right shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextBottom;  /* Text bottom shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern char TextRows;  /* Text rows shared across routines */
extern char ScrollTop;  /* Scroll top shared across routines */
extern char ScrollBottom;  /* Scroll bottom shared across routines */
extern char ResetScreenFlag[];  /* Referenced by ResetScreen */
extern char ResetScreenData[];  /* Referenced by ResetScreen */
extern char AutoWrap;  /* Auto wrap shared across routines */
extern char FontNumber;  /* Font number shared across routines */
extern char ButtonFocus;  /* Button focus shared across routines */
extern char RipDisabled;  /* RIP disabled shared across routines */
extern unsigned GraphClick, GraphClickSeg;  /* Used together in ResetScreen */
extern unsigned TextClick, TextClickSeg;  /* Used together in ResetScreen */
extern char ActiveCharset;  /* Active charset shared across routines */
extern char CharsetG0;  /* Charset g0 shared across routines */
extern int CaretImage;  /* Caret image shared across routines */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far clearviewport();
extern int far farfree();
extern int far setviewport();
extern int far DrawStatus();
extern int far BlinkCaret();
extern int far FreeRipFields();
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves LoadPalette in its own module. */
int far LoadPalette() { }
/* Local call target for BCC. The object joiner resolves SelectFont in its own module. */
int far SelectFont() { }

/* Restore text and graphics defaults and discard active fields. */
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
