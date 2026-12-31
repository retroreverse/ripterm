/* Toggle RIP. */

extern char RipDisabled;
extern char SwitchesTxtDisabled[];
extern char SwitchesTxtEnabled[];
extern char SwitchesFmtRipscripCommandsA[];
extern int far Message();

void far ToggleRip(void)
{
    RipDisabled = (char)(!RipDisabled);
    Message(-1, SwitchesFmtRipscripCommandsA, (RipDisabled != 0 ?
        SwitchesTxtEnabled : SwitchesTxtDisabled));
}
