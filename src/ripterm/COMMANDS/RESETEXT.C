/* Reset text. */

extern int far ResetAnsi();

int far ResetWindow() { }

void far ResetText(void)
{
    ResetAnsi();
    ResetWindow();
}
