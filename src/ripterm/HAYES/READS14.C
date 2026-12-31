/* Read s 14. */

extern int far ReadRegister();

/* Read s14. Calls ReadRegister. */
void far ReadS14(long port)
{
    ReadRegister(port, 14);
}
