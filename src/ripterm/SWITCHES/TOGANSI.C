/* Toggle ANSI. */

extern int AnsiDisabled;
extern char AnsiMessage[];
extern char SwitchesTxtDisabled[];
extern char SwitchesTxtEnabled[];
extern int far Message();

void far ToggleAnsi(void)
{
    AnsiDisabled = !AnsiDisabled;
    Message(-1, AnsiMessage, (AnsiDisabled ? SwitchesTxtDisabled :
        SwitchesTxtEnabled));
}
