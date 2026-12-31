/* Return char. */

int far SetRegister() { }

void far ReturnChar(long port, char value)
{
    SetRegister(port, 3, value);
}
