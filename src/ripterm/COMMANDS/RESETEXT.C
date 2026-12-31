/* Reset text. */

extern int far ResetAnsi();

/* Local call target for BCC. The object joiner resolves ResetWindow in its own module. */
int far ResetWindow() { }

/* Reset text. Calls ResetAnsi and ResetWindow. */
void far ResetText(void)
{
    ResetAnsi();
    ResetWindow();
}
