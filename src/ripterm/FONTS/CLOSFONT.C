/* Close fonts. */

extern int FontHandle;  /* Font handle shared across routines */
extern int far close();

/* Close fonts. Calls close. */
void far CloseFonts(void)
{
    if (FontHandle != (-1)) {
        close(FontHandle);
    }
    FontHandle = -1;
}
