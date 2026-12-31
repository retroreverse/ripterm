/* Focus on. */

extern char ButtonFocus;
extern int far setlinestyle();
extern int far setwritemode();
extern int far ApplyPen();

int far FocusRect() { }

void far FocusOn(void)
{
    if (ButtonFocus != 0) {
        setlinestyle(3, 0, 3);
        setwritemode(1);
        ButtonFocus = 0;
        FocusRect();
        ApplyPen();
    }
}
