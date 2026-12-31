/* Add macro. */

extern char MacroList[];  /* Macro list shared across routines */
extern int far farfree();
extern int far strcpy();
extern int far strlen();
extern long far GetMemory();
extern long far ListAppend();
extern int far SameMacro();

/* Local call target for BCC. The object joiner resolves FreeMacro in its own module. */
int far FreeMacro() { }

/* Add macro. Uses GetMemory and FreeMacro. */
long far AddMacro(long macro, long slot)
{
    long length;  /* Result from GetMemory */
    char far *cursor;  /* Result from GetMemory */

    if (!slot) {
        return 0L;
    }
    if (!(cursor = (char far *)GetMemory(8))) {
        return 0L;
    }
    if (!(length = GetMemory((strlen(slot)) + 1))) {
        farfree(cursor);
    done:;
        return 0L;
    }
    (*(long far *)(cursor + 4)) = length;
    (*(long far *)cursor) = macro;
    strcpy((*(long far *)(cursor + 4)), slot);
    if (!(ListAppend(MacroList, cursor, SameMacro))) {
        FreeMacro(cursor);
        goto done;
    }
    return cursor;
}
