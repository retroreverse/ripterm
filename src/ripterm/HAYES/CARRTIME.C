/* Carrier time. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Handle carrier time. Calls SetRegister. */
void far CarrierTime(long port, int value)
{
    SetRegister(port, 9, value);
}
