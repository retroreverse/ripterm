/* Return char. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Return character. Calls SetRegister. */
void far ReturnChar(long port, char value)
{
    SetRegister(port, 3, value);
}
