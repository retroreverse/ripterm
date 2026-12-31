/* Read s 14. */

extern int far ReadRegister();

void far ReadS14(long port)
{
    ReadRegister(port, 14);
}
