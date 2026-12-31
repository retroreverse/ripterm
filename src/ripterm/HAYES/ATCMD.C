/* Send a modem command and wait for the selected reply. */

#include <string.h>
#include <dos.h>

extern unsigned ReplyTime;
extern int AtCommandValue;
#define ReplyDelay ((long)MK_FP(AtCommandValue, ReplyTime))
extern char far *ReplyLimit;
extern void far WaitMillis();
extern int far WriteCommand();
extern long far ReadReply();

int far AtCommand(void far *port, char far *command)
{
    int result;
    long timeout;
    char reply[40];

    result = WriteCommand(port, command, 13);
    if (result < 0) {
finished:
        return result;
    }
    if (!ReplyDelay)
        goto finished;
    if (ReplyDelay > 0) {
        WaitMillis(port, ReplyDelay);
        return result;
    }
    timeout = -ReplyDelay;
    if (!ReplyLimit)
        return result;
    do {
        timeout = ReadReply(port, timeout, reply, sizeof(reply));
        if (timeout < 0)
            return (int)timeout;
        if (!timeout)
            return -22;
    } while (strcmp(ReplyLimit, reply));
    WaitMillis(port, 500L);
    goto finished;
}
