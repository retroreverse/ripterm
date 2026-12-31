/* Drop time. */

int far SetRegister() { }

void far DropTime(long port, int value)
{
    SetRegister(port, 10, value);
}
