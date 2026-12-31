/* Wrap text. */

extern int WrapY;  /* Shared by MeasureFace and WrapText */
extern int WrapLeft;  /* Wrap left shared across routines */
extern int WrapWidth;  /* Shared by MeasureFace and WrapText */
extern int WrapCharHeight;  /* Shared by MeasureFace and WrapText */
extern char WordwrapTxtBlank[];  /* Display text for WrapText */
extern int far HasText();

/* Local call target for BCC. The object joiner resolves DrawWords in its own module. */
int far DrawWords() { }

/* Handle wrap text. Calls DrawWords and HasText. */
void far WrapText(long x, int y)
{
    DrawWords(WrapLeft, WrapY, WrapWidth, y, (HasText(x) ? x :
        WordwrapTxtBlank));
    WrapY += WrapCharHeight + 3;
}
