/* Init macros. */

extern long MacroHead;  /* Macro head shared across routines */
extern long MacroTop;  /* Macro top shared across routines */

/* Local call target for BCC. The object joiner resolves ClearMacroRows in its own module. */
int far ClearMacroRows() { }
/* Local call target for BCC. The object joiner resolves ShowMacros in its own module. */
int far ShowMacros() { }

/* Initialize macros. Calls ClearMacroRows and ShowMacros. */
int far InitMacros(void)
{
    ClearMacroRows();
    MacroTop = MacroHead;
    ShowMacros();
    return 1;
}
