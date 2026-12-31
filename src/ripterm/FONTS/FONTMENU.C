/* Font menu. */

extern char DefaultFont;  /* Default font shared across routines */
extern char FontNames[];  /* Referenced by FontMenu */
extern char FontsTxtSystemFonts[];  /* Display text for FontMenu */
extern int far ResetScreen();
extern int far Choose();

/* Run the font menu. Calls Choose and ResetScreen. */
void far FontMenu(void)
{
    int value;  /* Result from Choose */

    value = Choose(200, 100, 6, FontNames, FontsTxtSystemFonts, DefaultFont,
        -1);
    if (value >= 0 && value < 5) {
        DefaultFont = (char)value;
        ResetScreen();
    }
}
