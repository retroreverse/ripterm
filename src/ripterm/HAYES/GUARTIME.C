/* Guard time. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Handle guard time. Calls SetRegister. */
void far GuardTime(long port, int value)
{
    SetRegister(port, 12, value);
}
