/* Font menu. */

extern char DefaultFont;
extern char FontNames[];
extern char FontsTxtSystemFonts[];
extern int far ResetScreen();
extern int far Choose();

void far FontMenu(void)
{
    int value;

    value = Choose(200, 100, 6, FontNames, FontsTxtSystemFonts, DefaultFont,
        -1);
    if (value >= 0 && value < 5) {
        DefaultFont = (char)value;
        ResetScreen();
    }
}
