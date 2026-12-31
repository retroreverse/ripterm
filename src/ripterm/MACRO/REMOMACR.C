/* Remove macro. */

extern char MacroList[];  /* Macro list shared across routines */
extern char far *MacroTop;  /* Macro top shared across routines */
extern int far farfree();
extern int far ListDelete();
extern long far ListForward();

/* Remove macro. Calls ListForward and ListDelete. */
void far RemoveMacro(int slot)
{
    char far *cursor;  /* Result from ListForward */
    char far *cursor2;  /* Cursor 2 */

    cursor = (char far *)ListForward(MacroTop, (long)(slot - 1));
    if ((*(long *)&cursor) == (*(long *)&MacroTop)) {
        if ((*(long far *)(MacroTop + 4))) {
            MacroTop = (*(char far * far *)(MacroTop + 4));
        } else {
            MacroTop = (*(char far * far *)MacroTop);
        }
    }
    cursor2 = (*(char far * far *)(cursor + 8));
    if (cursor2 && (*(long far *)(cursor2 + 4))) {
        farfree((*(long far *)(cursor2 + 4)));
    }
    ListDelete(MacroList, cursor, 1);
}
