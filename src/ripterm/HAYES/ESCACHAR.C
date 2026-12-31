/* Escape char. */

int far SetRegister() { }

void far EscapeChar(long port, char value)
{
    SetRegister(port, 2, value);
}
