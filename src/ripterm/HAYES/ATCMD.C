/* Send a modem command and wait for the selected reply. */

#include <string.h>
#include <dos.h>

extern unsigned ReplyTime;  /* Shared by SetModemTime and SetReplyTime */
extern int AtCommandValue;  /* At command value */
#define ReplyDelay ((long)MK_FP(AtCommandValue, ReplyTime))
extern char far *ReplyLimit;  /* Shared by AtCommand and SetReplyTime */
extern void far WaitMillis();
extern int far WriteCommand();
extern long far ReadReply();

/* Send a modem command and wait for the selected reply. Uses WriteCommand and ReadReply. */
int far AtCommand(void far *port, char far *command)
{
    int result;  /* Result from WriteCommand */
    long timeout;  /* Result from ReadReply */
    char reply[40];  /* Reply */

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
