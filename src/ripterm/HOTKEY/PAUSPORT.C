/* Pause port. */

extern char far *ComPort;  /* Com port shared across routines */

/* Ask the active communications driver to pause the port. */
void far PausePort(void)
{
    ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 1);
}
