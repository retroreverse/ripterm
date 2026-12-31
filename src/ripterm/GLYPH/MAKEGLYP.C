/* Make glyph. */

typedef struct {
    int pad1;  /* Layout padding */
    int pad2;  /* Layout padding */
    int fg;  /* Fg */
    int bg;  /* Bg */
    int pad3;  /* Layout padding */
    int pad4;  /* Layout padding */
    int underline;  /* Underline */
} AnsiRec;

extern unsigned char far *FontreadValue;  /* Fontread value shared across routines */
extern int FontOffset;  /* Shared by FontMetrics and MakeGlyph */
extern int GlyphHeight;  /* Shared by FontMetrics and MakeGlyph */
extern int GlyphWidth;  /* Shared by FontMetrics and MakeGlyph */
extern unsigned char far *MakeGlyphValue2;  /* Referenced by MakeGlyph */
extern unsigned char GlyphImage[];  /* Shared by FontMetrics and MakeGlyph */
extern unsigned char GlyphBits[];  /* Referenced by MakeGlyph */
extern AnsiRec far *AnsiState;  /* ANSI state shared across routines */
extern unsigned char MakeGlyphFlag5;  /* Referenced by MakeGlyph */
extern unsigned char MakeGlyphFlag4;  /* Referenced by MakeGlyph */
extern char MakeGlyphFlag3;  /* Referenced by MakeGlyph */
extern unsigned char MakeGlyphFlag2;  /* Referenced by MakeGlyph */
extern unsigned char MakeGlyphFlag;  /* Referenced by MakeGlyph */
extern unsigned char far *MakeGlyphValue12;  /* Referenced by MakeGlyph */
extern int MakeGlyphValue10;  /* Referenced by MakeGlyph */
extern int MakeGlyphValue9;  /* Referenced by MakeGlyph */
extern int MakeGlyphValue8;  /* Referenced by MakeGlyph */
extern int MakeGlyphValue7;  /* Referenced by MakeGlyph */
extern int MakeGlyphValue6;  /* Referenced by MakeGlyph */
extern int MakeGlyphValue5;  /* Referenced by MakeGlyph */
extern int MakeGlyphValue4;  /* Referenced by MakeGlyph */
extern int MakeGlyphValue3;  /* Referenced by MakeGlyph */
extern int MakeGlyphBuf;  /* Working buffer used by MakeGlyph */

/* Make glyph. Return GlyphImage. */
unsigned char far * far MakeGlyph(int ch)
{
    char off;  /* Off */
    int row;
    int fg, bg;  /* Fg, Bg */
    int lastRow;  /* Last row */

    fg = AnsiState->fg;
    bg = AnsiState->bg;
    if (!ch)
        ch = ' ';
    if (AnsiState->underline)
        MakeGlyphValue10 = 1;
    else
        MakeGlyphValue10 = 0;
    MakeGlyphValue2 = FontreadValue + (ch - 1) * FontOffset;
    MakeGlyphValue12 = GlyphBits;
    MakeGlyphBuf = bg & 8;
    MakeGlyphValue3 = bg & 4;
    MakeGlyphValue4 = bg & 2;
    MakeGlyphValue5 = bg & 1;
    MakeGlyphValue6 = fg & 8;
    MakeGlyphValue7 = fg & 4;
    MakeGlyphValue8 = fg & 2;
    MakeGlyphValue9 = fg & 1;
    if (GlyphWidth > 8) {
        for (row = 0; row < GlyphHeight; row++) {
            off = row * 2;
            MakeGlyphFlag = MakeGlyphValue2[MakeGlyphFlag3 = off];
            MakeGlyphFlag2 = MakeGlyphValue2[off + 1];
            if (GlyphHeight - 1 == row && MakeGlyphValue10) {
                MakeGlyphFlag = 0xff;
                MakeGlyphFlag2 = 0xff;
            }
            MakeGlyphFlag4 = ~MakeGlyphFlag;
            MakeGlyphFlag5 = ~MakeGlyphFlag2;
            *MakeGlyphValue12++ =
                (MakeGlyphBuf ? MakeGlyphFlag4 : 0) |
                (MakeGlyphValue6 ? MakeGlyphFlag : 0);
            *MakeGlyphValue12++ =
                (MakeGlyphBuf ? MakeGlyphFlag5 : 0) |
                (MakeGlyphValue6 ? MakeGlyphFlag2 : 0);
            *MakeGlyphValue12++ =
                (MakeGlyphValue3 ? MakeGlyphFlag4 : 0) |
                (MakeGlyphValue7 ? MakeGlyphFlag : 0);
            *MakeGlyphValue12++ =
                (MakeGlyphValue3 ? MakeGlyphFlag5 : 0) |
                (MakeGlyphValue7 ? MakeGlyphFlag2 : 0);
            *MakeGlyphValue12++ =
                (MakeGlyphValue4 ? MakeGlyphFlag4 : 0) |
                (MakeGlyphValue8 ? MakeGlyphFlag : 0);
            *MakeGlyphValue12++ =
                (MakeGlyphValue4 ? MakeGlyphFlag5 : 0) |
                (MakeGlyphValue8 ? MakeGlyphFlag2 : 0);
            *MakeGlyphValue12++ =
                (MakeGlyphValue5 ? MakeGlyphFlag4 : 0) |
                (MakeGlyphValue9 ? MakeGlyphFlag : 0);
            *MakeGlyphValue12++ =
                (MakeGlyphValue5 ? MakeGlyphFlag5 : 0) |
                (MakeGlyphValue9 ? MakeGlyphFlag2 : 0);
        }
    } else {
        for (row = 0; row < GlyphHeight; row++) {
            MakeGlyphFlag = *MakeGlyphValue2++;
            MakeGlyphFlag4 = ~MakeGlyphFlag;
            if (GlyphHeight - 1 == row && MakeGlyphValue10)
                MakeGlyphFlag = 0xff;
            *MakeGlyphValue12++ =
                (MakeGlyphBuf ? MakeGlyphFlag4 : 0) |
                (MakeGlyphValue6 ? MakeGlyphFlag : 0);
            *MakeGlyphValue12++ =
                (MakeGlyphValue3 ? MakeGlyphFlag4 : 0) |
                (MakeGlyphValue7 ? MakeGlyphFlag : 0);
            *MakeGlyphValue12++ =
                (MakeGlyphValue4 ? MakeGlyphFlag4 : 0) |
                (MakeGlyphValue8 ? MakeGlyphFlag : 0);
            *MakeGlyphValue12++ =
                (MakeGlyphValue5 ? MakeGlyphFlag4 : 0) |
                (MakeGlyphValue9 ? MakeGlyphFlag : 0);
        }
    }
    return GlyphImage;
}
