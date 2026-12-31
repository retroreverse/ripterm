/* Init macros. */

extern long MacroHead;
extern long MacroTop;

int far ClearMacroRows() { }
int far ShowMacros() { }

int far InitMacros(void)
{
    ClearMacroRows();
    MacroTop = MacroHead;
    ShowMacros();
    return 1;
}
