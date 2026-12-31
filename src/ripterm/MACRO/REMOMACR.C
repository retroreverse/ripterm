/* Remove macro. */

extern char MacroList[];
extern char far *MacroTop;
extern int far farfree();
extern int far ListDelete();
extern long far ListForward();

void far RemoveMacro(int slot)
{
    char far *cursor;
    char far *cursor2;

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
