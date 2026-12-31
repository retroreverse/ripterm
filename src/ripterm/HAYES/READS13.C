/* Read s 13. */

extern int far ReadRegister();

/* Read s13. Calls ReadRegister. */
void far ReadS13(long port)
{
    ReadRegister(port, 13);
}
