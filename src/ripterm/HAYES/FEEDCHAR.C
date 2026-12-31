/* Feed char. */

int far SetRegister() { }

void far FeedChar(long port, char value)
{
    SetRegister(port, 4, value);
}
