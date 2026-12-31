/* Drop time. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Drop time. Calls SetRegister. */
void far DropTime(long port, int value)
{
    SetRegister(port, 10, value);
}
