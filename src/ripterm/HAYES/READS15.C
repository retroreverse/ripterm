/* Read s 15. */

extern int far ReadRegister();

/* Read s15. Calls ReadRegister. */
void far ReadS15(long port)
{
    ReadRegister(port, 15);
}
