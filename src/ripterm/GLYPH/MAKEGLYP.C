/* Make glyph. */

typedef struct {
    int pad1;
    int pad2;
    int fg;
    int bg;
    int pad3;
    int pad4;
    int underline;
} AnsiRec;

extern unsigned char far *FontreadValue;
extern int FontOffset;
extern int GlyphHeight;
extern int GlyphWidth;
extern unsigned char far *MakeGlyphValue2;
extern unsigned char GlyphImage[];
extern unsigned char GlyphBits[];
extern AnsiRec far *AnsiState;
extern unsigned char MakeGlyphFlag5;
extern unsigned char MakeGlyphFlag4;
extern char MakeGlyphFlag3;
extern unsigned char MakeGlyphFlag2;
extern unsigned char MakeGlyphFlag;
extern unsigned char far *MakeGlyphValue12;
extern int MakeGlyphValue10;
extern int MakeGlyphValue9;
extern int MakeGlyphValue8;
extern int MakeGlyphValue7;
extern int MakeGlyphValue6;
extern int MakeGlyphValue5;
extern int MakeGlyphValue4;
extern int MakeGlyphValue3;
extern int MakeGlyphBuf;

unsigned char far * far MakeGlyph(int ch)
{
    char off;
    int row;
    int fg, bg;
    int lastRow;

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
