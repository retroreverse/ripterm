/* Auto answer. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Handle auto answer. Calls SetRegister. */
void far AutoAnswer(long port, int value)
{
    SetRegister(port, 0, value);  /* rings before answer */
}
