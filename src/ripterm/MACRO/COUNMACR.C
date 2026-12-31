/* Count macros. */

extern char MacroMarks[];

int far CountMacros(void)
{
    int i, j;

    i = 0;
    j = 1;
    for (; j <= 5; j++) {
        if ((MacroMarks[j * 56]) != 0) {
            i++;
        }
    }
    return i;
}
