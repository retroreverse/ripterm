/* Auto answer. */

int far SetRegister() { }

void far AutoAnswer(long port, int value)
{
    SetRegister(port, 0, value);  /* rings before answer */
}
