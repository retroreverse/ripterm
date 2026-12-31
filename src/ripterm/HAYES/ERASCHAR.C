/* Erase char. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Erase character. Calls SetRegister. */
void far EraseChar(long port, char value)
{
    SetRegister(port, 5, value);
}
