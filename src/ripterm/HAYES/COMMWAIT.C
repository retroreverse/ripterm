/* Comma wait. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Wait comma. Calls SetRegister. */
void far CommaWait(long port, int value)
{
    SetRegister(port, 8, value);
}
