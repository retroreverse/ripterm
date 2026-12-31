/* Erase char. */

int far SetRegister() { }

void far EraseChar(long port, char value)
{
    SetRegister(port, 5, value);
}
