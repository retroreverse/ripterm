/* Toggle RIP. */

extern char RipDisabled;  /* RIP disabled shared across routines */
extern char SwitchesTxtDisabled[];  /* Display text for ToggleAnsi */
extern char SwitchesTxtEnabled[];  /* Display text for ToggleAnsi */
extern char SwitchesFmtRipscripCommandsA[];  /* Format template for ToggleRip */
extern int far Message();

/* Toggle RIP. Calls Message. */
void far ToggleRip(void)
{
    RipDisabled = (char)(!RipDisabled);
    Message(-1, SwitchesFmtRipscripCommandsA, (RipDisabled != 0 ?
        SwitchesTxtEnabled : SwitchesTxtDisabled));
}
