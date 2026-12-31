/* Carrier wait. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Wait carrier. Calls SetRegister. */
void far CarrierWait(long port, int value)
{
    SetRegister(port, 7, value);
}
