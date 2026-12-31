/* Wrap text. */

extern int WrapY;
extern int WrapLeft;
extern int WrapWidth;
extern int WrapCharHeight;
extern char WordwrapTxtBlank[];
extern int far HasText();

int far DrawWords() { }

void far WrapText(long x, int y)
{
    DrawWords(WrapLeft, WrapY, WrapWidth, y, (HasText(x) ? x :
        WordwrapTxtBlank));
    WrapY += WrapCharHeight + 3;
}
