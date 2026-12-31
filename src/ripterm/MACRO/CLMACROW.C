/* Clear macro rows. */

extern char MacroFlag[];  /* Macro flag shared across routines */

/* Local call target for BCC. The object joiner resolves SetMacroRow in its own module. */
int far SetMacroRow() { }

/* Clear macro rows. Calls SetMacroRow. */
void far ClearMacroRows(void)
{
    int i;

    i = 1;
    while (i <= 5) {
        SetMacroRow(i, MacroFlag);
        i++;
    }
}
