/* Transfer status. */

extern char XferwinFmtS[];  /* Format template for XferStatus */

/* Local call target for BCC. The object joiner resolves XferMessage in its own module. */
int far XferMessage() { }

/* Handle transfer status. Calls XferMessage. */
void far XferStatus(long text)
{
    XferMessage(XferwinFmtS, text);
}
