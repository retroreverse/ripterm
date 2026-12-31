/* Pointer visibility. */

extern int MouseVisible;  /* Mouse visible shared across routines */
extern int MouseInstalled;  /* Mouse installed shared across routines */

/* Determine the mouse shown. Called by ShowHelp. */
int far MouseShown(void)
{
    if (MouseInstalled) {
        return MouseVisible;
    } else {
        return 0;
    }
}
