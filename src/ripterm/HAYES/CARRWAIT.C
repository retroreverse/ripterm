/* Carrier wait. */

int far SetRegister() { }

void far CarrierWait(long port, int value)
{
    SetRegister(port, 7, value);
}
