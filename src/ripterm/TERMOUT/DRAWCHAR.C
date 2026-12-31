/* Map a terminal character and plot its glyph. */

extern char CursorCol;  /* Cursor column shared across routines */
extern char CursorRow;  /* Cursor row shared across routines */
extern char TextLeft;  /* Text left shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern char ScrollBottom;  /* Scroll bottom shared across routines */
extern char AutoWrap;  /* Auto wrap shared across routines */
extern char FontHeights[];  /* Font heights shared across routines */
extern char FontNumber;  /* Font number shared across routines */
extern char ActiveCharset;  /* Active charset shared across routines */
extern char CharsetG0;  /* Charset g0 shared across routines */
extern char CharsetG1;  /* Referenced by DrawChar */
extern char LineChars[];  /* Referenced by DrawChar */
extern char AltChars[];  /* Referenced by DrawChar */
extern int CaretState;  /* Caret state shared across routines */
extern int CaretImage;  /* Caret image shared across routines */
extern char LeftMasks[];  /* Referenced by DrawChar */
extern char RightMasks[];  /* Referenced by DrawChar */
extern int StatusVisible;  /* Status visible shared across routines */
extern char far *AnsiState;  /* ANSI state shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int far RowPixels();
extern int far CellHeight();
extern int far CellWidth();
extern int far ScreenX();
extern int far ScreenY();
extern int far ToggleStatus();
extern int far ScrollUp();
extern int far ShowCaret();
extern int far HideCaret();
extern long far MakeGlyph();
extern int far HideMouse();
extern int far PutGlyph();
extern int far PlotGlyph();
extern int far MaskGlyph();
extern int far BlitGlyph();
extern int far XorGlyph();

/* Map a terminal character and plot its glyph. Uses RowPixels and ShowCaret. */
void far DrawChar(unsigned char ch)
{
    int edge, x, y;  /* Local copy of ScrollBottom */
    long glyph;  /* Glyph */
    int width;  /* Result from CellWidth */
    int glyphSeg;  /* Glyph seg */
    int glyphOfs;  /* Glyph ofs */
    int lastRow;  /* Last row */

    if (StatusVisible && (((RowPixels(ScrollBottom)) + (CellHeight())) - 1)
        >= (MaxY - 13)) {
        edge = ((lastRow = ScrollBottom - 1) < 1 ? 1 : lastRow);
    } else {
        edge = ScrollBottom;
    }
    width = CellWidth();
    if (ch != 0) {
        if (ch < 128) {
            if (ActiveCharset == 0) {
                if (CharsetG0 == 1) {
                    ch = LineChars[ch];
                } else {
                    if (CharsetG0 == 2) {
                        ch = AltChars[ch];
                    }
                }
            } else {
                if (CharsetG1 == 1) {
                    ch = LineChars[ch];
                } else {
                    if (CharsetG1 == 2) {
                        ch = AltChars[ch];
                    }
                }
            }
        }
        if (CursorCol >= TextCols) {
            if (AutoWrap != 0) {
                HideCaret();
                CaretState = 1;
                CaretImage = 0;
                CursorCol = 0;
                CursorRow++;
                if ((CursorRow + TextTop) == (edge + 1)) {
                    ScrollUp((*(int far *)(AnsiState + 6)));
                    CursorRow--;
                }
            } else {
                HideCaret();
                CursorCol = TextCols - 1;
            }
        }
        CaretState = 1;
        CaretImage = 0;
        if (StatusVisible) {
            while ((ScreenY(CursorRow, TextTop)) >= (MaxY - 13)) {
                CursorRow--;
                if (CursorRow < 0) {
                    CursorRow++;
                    ToggleStatus();
                    HideMouse();
                    break;
                }
            }
        }
        glyph = (long)((char far *)MakeGlyph(ch) + 4);
        glyphSeg = (*(int *)((char *)&glyph + 2));
        glyphOfs = (*(int *)(char *)&glyph);
        x = ScreenX(CursorCol, TextLeft);
        y = ScreenY(CursorRow, TextTop);
        edge = x % 8;  /* bit position in the plane */
        if (width == 8) {  /* no masking for a full cell */
            PutGlyph(-24576, (y * 80) + (x >> 3), glyphSeg, glyphOfs,
                (*(signed char *)&FontHeights[FontNumber << 1]));
        } else {
            if (width == 7) {
                if (!edge) {
                    MaskGlyph(-24576, (y * 80) + (x >> 3), glyphSeg, glyphOfs,
                        (*(signed char *)&FontHeights[FontNumber << 1]));
                } else {
                    if (edge == 1) {
                        BlitGlyph(-24576, (y * 80) + (x >> 3), glyphSeg,
                            glyphOfs, (*(signed char
                            *)&FontHeights[FontNumber << 1]));
                    } else {
                        XorGlyph(-24576, (y * 80) + (x >> 3), glyphSeg,
                            glyphOfs, (*(signed char
                            *)&FontHeights[FontNumber << 1]), edge,
                            (*(unsigned char *)&LeftMasks[edge]), (*(unsigned
                            char *)&RightMasks[edge]));
                    }
                }
            } else {
                PlotGlyph(-24576, (y * 80) + (x >> 3), glyphSeg, glyphOfs,
                    (*(signed char *)&FontHeights[FontNumber << 1]));
            }
        }
        CursorCol++;
        ShowCaret();
    }
}
