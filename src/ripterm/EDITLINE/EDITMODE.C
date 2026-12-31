/* Edit mode. */

extern long InsertMode;  /* Insert mode shared across routines */

/* Set insert mode to mode. */
void far EditMode(long mode)
{
    InsertMode = mode;
}
