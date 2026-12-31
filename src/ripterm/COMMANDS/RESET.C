/* Reset terminal. */

extern int far ResetAnsi();
extern int far ResetScreen();

/* Reset terminal. Calls ResetAnsi and ResetScreen. */
void far ResetTerminal(void)
{
    ResetAnsi();
    ResetScreen();
}
