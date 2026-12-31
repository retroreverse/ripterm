/* Feed char. */

/* Local call target for BCC. The object joiner resolves SetRegister in its own module. */
int far SetRegister() { }

/* Handle feed character. Calls SetRegister. */
void far FeedChar(long port, char value)
{
    SetRegister(port, 4, value);
}
