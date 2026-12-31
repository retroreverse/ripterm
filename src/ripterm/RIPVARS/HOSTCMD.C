/* Host command. */

extern char far *WorkBuf;  /* Working buffer used by AboutPanel */

/* Local call target for BCC. The object joiner resolves ExpandHost in its own module. */
int far ExpandHost() { }
/* Local call target for BCC. The object joiner resolves SendHost in its own module. */
int far SendHost() { }

/* Handle host command. Calls ExpandHost and SendHost. */
void far HostCommand(long context, long command)
{
    if (context) ;
    ExpandHost(command, WorkBuf + 25000, 4095);
    SendHost(WorkBuf + 25000);
}
