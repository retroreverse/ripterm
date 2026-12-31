/* Ring count. */

extern int far ReadRegister();

void far RingCount(long port)
{
    ReadRegister(port, 1);
}
