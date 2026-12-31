/* Show buttons. */

extern int ButtonState;
extern int ButtonCleanup;
extern int far atexit();
extern int far FreeButtonImage();

int far ShowButton() { }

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
