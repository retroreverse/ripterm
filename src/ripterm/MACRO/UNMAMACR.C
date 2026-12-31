/* Unmark macros. */

extern char MacroMarks[];  /* Macro marks shared across routines */

/* Unmark macros. */
void far UnmarkMacros(void)
{
    int i;

    i = 1;
    while (i <= 5) {
        MacroMarks[i * 56] = 0;
        i++;
    }
}
