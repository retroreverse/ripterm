/* Map a terminal character and plot its glyph. */

extern char CursorCol;
extern char CursorRow;
extern char TextLeft;
extern char TextTop;
extern char TextCols;
extern char ScrollBottom;
extern char AutoWrap;
extern char FontHeights[];
extern char FontNumber;
extern char ActiveCharset;
extern char CharsetG0;
extern char CharsetG1;
extern char LineChars[];
extern char AltChars[];
extern int CaretState;
extern int CaretImage;
extern char LeftMasks[];
extern char RightMasks[];
extern int StatusVisible;
extern char far *AnsiState;
extern int MaxY;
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

void far DrawChar(unsigned char ch)
{
    int edge, x, y;
    long glyph;
    int width;
    int glyphSeg;
    int glyphOfs;
    int lastRow;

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
