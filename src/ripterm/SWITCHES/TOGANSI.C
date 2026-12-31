/* Toggle ANSI. */

extern int AnsiDisabled;  /* Shared by ToggleAnsi and TermChar */
extern char AnsiMessage[];  /* Referenced by ToggleAnsi */
extern char SwitchesTxtDisabled[];  /* Display text for ToggleAnsi */
extern char SwitchesTxtEnabled[];  /* Display text for ToggleAnsi */
extern int far Message();

/* Toggle ANSI. Calls Message. */
void far ToggleAnsi(void)
{
    AnsiDisabled = !AnsiDisabled;
    Message(-1, AnsiMessage, (AnsiDisabled ? SwitchesTxtDisabled :
        SwitchesTxtEnabled));
}
