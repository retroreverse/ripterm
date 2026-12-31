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

int far AppendNumber() { }
int far AtCommand() { }
int far WriteCommand() { }

int far ReadRegister(void far *port, int reg)
{
    int result, i;
    unsigned char value;
    long timeout;
    char reply[40];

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
