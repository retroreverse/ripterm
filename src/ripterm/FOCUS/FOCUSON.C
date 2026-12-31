/* Focus on. */

extern char ButtonFocus;  /* Button focus shared across routines */
extern int far setlinestyle();
extern int far setwritemode();
extern int far ApplyPen();

/* Local call target for BCC. The object joiner resolves FocusRect in its own module. */
int far FocusRect() { }

/* Handle focus on. Calls FocusRect and ApplyPen. */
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
