/* Ring count. */

extern int far ReadRegister();

/* Count ring. Calls ReadRegister. */
void far RingCount(long port)
{
    ReadRegister(port, 1);
}
