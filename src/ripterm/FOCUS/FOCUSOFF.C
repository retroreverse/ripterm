/* Focus off. */

extern unsigned char ButtonCount;
extern char ButtonFocus;
extern char FocusShown;
extern int far setlinestyle();
extern int far setwritemode();
extern int far ApplyPen();

int far FocusRect() { }

void far FocusOff(int x)
{
    if (ButtonCount > 0) {
        setlinestyle(3, 0, 3);
        setwritemode(1);
        if (ButtonFocus != 0) {
            if (ButtonCount == 1) {
                return;
            }
            FocusRect();
            if (!x) {
                if ((FocusShown = FocusShown + 1) >= ButtonCount) {
                    FocusShown = 0;
                }
            } else {
                if ((FocusShown = FocusShown - 1) <= 0) {
                    FocusShown = ButtonCount - 1;
                }
            }
        } else {
            FocusShown = 0;
            ButtonFocus = 1;
        }
        FocusRect();
        ApplyPen();
    }
}
