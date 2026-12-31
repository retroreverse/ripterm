/* Clear macro rows. */

extern char MacroFlag[];

int far SetMacroRow() { }

void far ClearMacroRows(void)
{
    int i;

    i = 1;
    while (i <= 5) {
        SetMacroRow(i, MacroFlag);
        i++;
    }
}
