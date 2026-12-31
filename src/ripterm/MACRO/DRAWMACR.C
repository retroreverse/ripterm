/* Draw macros. */

extern char MacroTable[];
extern int far ShowButton();

void far DrawMacros(long macro)
{
    int i;

    i = 1;
    while (i <= 5) {
        ShowButton(macro, i, MacroTable);
        i++;
    }
}
