/* Hit button. */

extern char far *Buttons;  /* Buttons shared across routines */
extern unsigned char ButtonCount;  /* Button count shared across routines */

/* Determine the hit button. Called by MouseAction. */
int far HitButton(int x, int y)
{
    int i;

    i = ButtonCount - 1;
    while (i >= 0) {
        if ((*(int far *)(Buttons + (i * 72))) <= x && (*(int far *)(Buttons
            + (i * 72) + 4)) >= x && (*(int far *)(Buttons + (i * 72) + 2))
            <= y && (*(int far *)(Buttons + (i * 72) + 6)) >= y) {
            return i;
        }
        i--;
    }
    return -1;
}
