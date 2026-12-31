/* Show buttons. */

extern int ButtonState;  /* Shared by PaintLabel and ShowButtons */
extern int ButtonCleanup;  /* Referenced by ShowButtons */
extern int far atexit();
extern int far FreeButtonImage();

/* Local call target for BCC. The object joiner resolves ShowButton in its own module. */
int far ShowButton() { }

/* Show buttons. Calls ShowButton. */
void far ShowButtons(long data, int count, long target)
{
    int i;

    if (!ButtonCleanup) {
        atexit(FreeButtonImage);
        ButtonCleanup = 1;
    }
    ButtonState = 1;
    i = 0;
    while (i < count) {
        ShowButton(data, i, target);
        i++;
    }
    ButtonState = 0;
}
