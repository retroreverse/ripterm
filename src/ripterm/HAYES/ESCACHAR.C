/* Escape char. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Handle escape character. Calls SetRegister. */
void far EscapeChar(long port, char value)
{
    SetRegister(port, 2, value);
}
