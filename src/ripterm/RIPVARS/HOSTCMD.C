/* Host command. */

extern char far *WorkBuf;

int far ExpandHost() { }
int far SendHost() { }

void far HostCommand(long context, long command)
{
    if (context) ;
    ExpandHost(command, WorkBuf + 25000, 4095);
    SendHost(WorkBuf + 25000);
}
