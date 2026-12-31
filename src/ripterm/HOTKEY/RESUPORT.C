/* Resume port. */

extern char far *ComPort;

void far ResumePort(void)
{
    ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 0);
}
