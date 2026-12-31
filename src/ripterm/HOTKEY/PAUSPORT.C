/* Pause port. */

extern char far *ComPort;

void far PausePort(void)
{
    ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 1);
}
