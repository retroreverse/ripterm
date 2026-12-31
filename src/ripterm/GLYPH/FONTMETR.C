/* Font metrics. */

extern char FontWidths[];
extern char FontNumber;
extern char FontSteps[];
extern char FontSizes[];
extern char far *FontData;
extern int FontOffset;
extern char GlyphHeight[];
extern char GlyphWidth[];
extern int GlyphSize;
extern char GlyphImage[];
extern char GlyphWidthHi[];
extern char GlyphBottom;
extern char GlyphHeightHi;

void far FontMetrics(void)
{
    GlyphSize = (*(int *)&FontSizes[FontNumber << 1]);
    FontOffset = (*(int far *)(FontData + (FontNumber * 42) + 34));
    (*(int *)GlyphWidth) = (*(signed char *)&FontWidths[FontNumber << 1]);
    (*(int *)GlyphHeight) = (*(int *)&FontSteps[FontNumber << 1]);
    (*(unsigned char *)GlyphImage) = (*(char *)GlyphWidth) + 255;
    (*(char *)GlyphWidthHi) = 0;
    (*(unsigned char *)&GlyphBottom) = (*(char *)GlyphHeight) + 255;
    GlyphHeightHi = 0;
    GlyphImage[GlyphSize] = 0;
    GlyphWidthHi[GlyphSize] = 0;
}
