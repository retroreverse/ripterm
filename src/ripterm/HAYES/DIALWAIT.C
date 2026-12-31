/* Dial wait. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Wait dial. Calls SetRegister. */
void far DialWait(long port, int value)
{
    SetRegister(port, 6, value);
}
