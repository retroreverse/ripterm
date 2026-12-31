/* Free macro. */

extern int far farfree();

/* Free macro. Calls farfree. */
int far FreeMacro(char far *macro)
{
    if (macro) {
        if ((*(long far *)(macro + 4))) {
            farfree((*(long far *)(macro + 4)));
        }
        farfree(macro);
        return 1;
    }
    return 0;
}
