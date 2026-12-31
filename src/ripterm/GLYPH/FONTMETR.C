/* Font metrics. */

extern char FontWidths[];  /* Font widths shared across routines */
extern char FontNumber;  /* Font number shared across routines */
extern char FontSteps[];  /* Font steps shared across routines */
extern char FontSizes[];  /* Referenced by FontMetrics */
extern char far *FontData;  /* Font data shared across routines */
extern int FontOffset;  /* Shared by FontMetrics and MakeGlyph */
extern char GlyphHeight[];  /* Shared by FontMetrics and MakeGlyph */
extern char GlyphWidth[];  /* Shared by FontMetrics and MakeGlyph */
extern int GlyphSize;  /* Referenced by FontMetrics */
extern char GlyphImage[];  /* Shared by FontMetrics and MakeGlyph */
extern char GlyphWidthHi[];  /* Referenced by FontMetrics */
extern char GlyphBottom;  /* Referenced by FontMetrics */
extern char GlyphHeightHi;  /* Referenced by FontMetrics */

/* Handle font metrics. */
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
