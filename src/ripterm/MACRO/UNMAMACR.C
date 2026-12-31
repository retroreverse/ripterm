/* Unmark macros. */

extern char MacroMarks[];

void far UnmarkMacros(void)
{
    int i;

    i = 1;
    while (i <= 5) {
        MacroMarks[i * 56] = 0;
        i++;
    }
}
