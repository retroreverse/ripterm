/* Icon error. */

extern char TextFormat[];
extern char far *ComPort;
extern int far close();
extern int far Message();

int far IconError(int handle, int reason, long text)
{
    Message(reason, TextFormat, text);
    close(handle);
    ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 0);
    return 0;
}
