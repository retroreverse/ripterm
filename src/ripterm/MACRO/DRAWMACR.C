/* Draw macros. */

extern char MacroTable[];  /* Shared by DrawMacros and MacroDialog */
extern int far ShowButton();

/* Draw macros. Calls ShowButton. */
void far DrawMacros(long macro)
{
    int i;

    i = 1;
    while (i <= 5) {
        ShowButton(macro, i, MacroTable);
        i++;
    }
}
