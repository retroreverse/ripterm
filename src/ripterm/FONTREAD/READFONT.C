/* Seek through the font index to the glyph data. */

extern long FontreadValue;
extern char far *FontData;
extern int FontHandle;
extern char FontreadFmtCannotReadFontInd[];
extern char FontreadFmtCannotReadFontD[];
extern long far lseek();
extern int far read();
extern int far ErrorBox();

int far ReadFont(int src)
{
    if ((lseek(FontHandle, (*(long far *)(FontData + (src * 42) + 38)), 0))
        == (-1L)) {
        ErrorBox(FontreadFmtCannotReadFontInd, src);
        return 0;
    }
    if ((read(FontHandle, FontreadValue, (int)(255L * (*(long far *)(FontData
        + (src * 42) + 34))))) != ((int)(255L * (*(long far *)(FontData +
        (src * 42) + 34))))) {
        ErrorBox(FontreadFmtCannotReadFontD, src);
        return 0;
    }
    return 1;
}
