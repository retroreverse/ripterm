/* Icon error. */

extern char TextFormat[];  /* Referenced by IconError */
extern char far *ComPort;  /* Com port shared across routines */
extern int far close();
extern int far Message();

/* Determine the icon error. Calls Message. */
int far IconError(int handle, int reason, long text)
{
    Message(reason, TextFormat, text);
    close(handle);
    ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 0);
    return 0;
}
