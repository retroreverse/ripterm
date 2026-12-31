/* Select font. */

extern int SetupFont;  /* Setup font shared across routines */
extern char FontNumber;  /* Font number shared across routines */
extern char DefaultFont;  /* Default font shared across routines */
extern char RipresetTxtCannotLoadAnyFont[];  /* Display text for SelectFont */
extern char RipresetFmtFontDUnavailable[];  /* Format template for SelectFont */
extern int far ReadFont();
extern int far FontMetrics();
extern int far Message();
extern int far Quit();

/* Select font. Uses ReadFont and FontMetrics. */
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
