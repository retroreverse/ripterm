/* Guard time. */

int far SetRegister() { }

void far GuardTime(long port, int value)
{
    SetRegister(port, 12, value);
}
