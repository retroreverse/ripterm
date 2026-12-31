/* Close fonts. */

extern int FontHandle;
extern int far close();

void far CloseFonts(void)
{
    if (FontHandle != (-1)) {
        close(FontHandle);
    }
    FontHandle = -1;
}
