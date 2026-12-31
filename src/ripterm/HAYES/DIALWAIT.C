/* Dial wait. */

int far SetRegister() { }

void far DialWait(long port, int value)
{
    SetRegister(port, 6, value);
}
