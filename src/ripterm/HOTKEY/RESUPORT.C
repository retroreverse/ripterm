/* Resume port. */

extern char far *ComPort;  /* Com port shared across routines */

/* Ask the active communications driver to resume the port. */
void far ResumePort(void)
{
    ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 0);
}
