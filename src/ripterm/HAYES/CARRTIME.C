/* Carrier time. */

int far SetRegister() { }

void far CarrierTime(long port, int value)
{
    SetRegister(port, 9, value);
}
