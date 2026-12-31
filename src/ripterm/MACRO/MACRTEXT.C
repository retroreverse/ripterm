/* Macro text. */

extern char MacroLabel1Ptr[];  /* Shared by MacroText and SetMacroRow */
extern int far strcpy();
extern int far TrimRight();
extern int far TrimLeft();

/* Determine the macro text. Calls TrimLeft and TrimRight. */
int far MacroText(int macro)
{
    char buf[128];  /* Passed to strcpy */

    strcpy(buf, (*(long *)&MacroLabel1Ptr[macro * 56]));
    TrimLeft(buf);
    TrimRight(buf);
    if (!(*(signed char *)buf)) {
        return 1;
    }
    return 0;
}
