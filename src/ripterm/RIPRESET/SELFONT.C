/* Select font. */

extern int SetupFont;
extern char FontNumber;
extern char DefaultFont;
extern char RipresetTxtCannotLoadAnyFont[];
extern char RipresetFmtFontDUnavailable[];
extern int far ReadFont();
extern int far FontMetrics();
extern int far Message();
extern int far Quit();

void far SelectFont(void)
{
    if (DefaultFont >= 5) {
        DefaultFont = 0;
        SetupFont = 0;
    }
    if (FontNumber != DefaultFont) {
        if (!(ReadFont((char)(FontNumber = DefaultFont)))) {
            FontNumber = 0;
            SetupFont = 0;
            if (!(ReadFont(FontNumber))) {
                Message(-1, RipresetTxtCannotLoadAnyFont);
                Quit(80);
            } else {
                Message(-1, RipresetFmtFontDUnavailable, DefaultFont);
            }
        }
        FontMetrics();
    }
}
