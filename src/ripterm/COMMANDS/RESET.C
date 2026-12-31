/* Reset terminal. */

extern int far ResetAnsi();
extern int far ResetScreen();

void far ResetTerminal(void)
{
    ResetAnsi();
    ResetScreen();
}
