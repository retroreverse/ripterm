/* Comma wait. */

int far SetRegister() { }

void far CommaWait(long port, int value)
{
    SetRegister(port, 8, value);
}
