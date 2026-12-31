/* Transfer status. */

extern char XferwinFmtS[];

int far XferMessage() { }

void far XferStatus(long text)
{
    XferMessage(XferwinFmtS, text);
}
