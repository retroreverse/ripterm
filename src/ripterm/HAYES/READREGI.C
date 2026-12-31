/* Read a numeric response to an S register query. */

#include <ctype.h>
#include <dos.h>

#define ReadPrefix MK_FP(_DS, 0xc5c2)
#define QueryMark  MK_FP(_DS, 0xc5c6)
#define EmptyCmd   MK_FP(_DS, 0xc5c8)

extern int far strcat();
extern int far strcpy();
extern int far strlen();
extern long far ReadReply();

/* Local call target for BCC. The object joiner resolves AppendNumber in its own module. */
int far AppendNumber() { }
/* Local call target for BCC. The object joiner resolves AtCommand in its own module. */
int far AtCommand() { }
/* Local call target for BCC. The object joiner resolves WriteCommand in its own module. */
int far WriteCommand() { }

/* Read a numeric response to an S register query. Uses AppendNumber and AtCommand. */
int far ReadRegister(void far *port, int reg)
{
    int result, i;  /* Result from WriteCommand */
    unsigned char value;  /* Value returned to the caller */
    long timeout;  /* Result from ReadReply */
    char reply[40];  /* Passed to strcpy */

    strcpy(reply, ReadPrefix);
    AppendNumber(reply, reg);
    strcat(reply, QueryMark);
    result = WriteCommand(port, reply, 13);
    if (result < 0) {
        return result;
    }
    timeout = 1500L;
    do {
        timeout = ReadReply(port, timeout, reply, 40);
        if (timeout < 0L) {
            return (int)timeout;
        }
        if (!timeout) {
            return -23;
        }
        value = 0;
        i = 0;
        while (strlen(reply) > i) {
            if (!isdigit(reply[i])) {
                break;
            }
            value *= 10;
            value = value + reply[i] - '0';
            i++;
        }
    } while (i <= 0 || strlen(reply) != i);
    result = AtCommand(port, EmptyCmd);
    if (result < 0) {
        return result;
    }
    return value;
}
