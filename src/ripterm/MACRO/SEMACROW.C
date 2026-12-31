/* Set macro row. */

extern char MacroLabel1Ptr[];  /* Shared by MacroText and SetMacroRow */
extern char MacroFmt4242S[];  /* Format template for SetMacroRow */
extern int far setmem(char far *, int, char);
extern int far strncpy();
extern long far Format();

/* Set macro row. Calls Format. */
long far SetMacroRow(int row, long text)
{
    setmem((char far *)(*(long *)&MacroLabel1Ptr[row * 56]), 45, (char)0);
    strncpy((*(long *)&MacroLabel1Ptr[row * 56]), Format(MacroFmt4242S, text),
        44);
    return (*(long *)&MacroLabel1Ptr[row * 56]);
}
