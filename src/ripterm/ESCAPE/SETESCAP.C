/* Transfer escape key. */

extern int EscapeKeyCode;  /* Escape key code shared across routines */

/* Set escape key code to key. */
void far SetEscape(int key)
{
    EscapeKeyCode = key;
}
