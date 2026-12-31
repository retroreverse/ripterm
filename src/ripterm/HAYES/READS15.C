/* Read s 15. */

extern int far ReadRegister();

void far ReadS15(long port)
{
    ReadRegister(port, 15);
}
