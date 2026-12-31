/* Read a modem response until carriage return or timeout. */

typedef struct {
    char info[18];  /* Info */
    int (far *read)();  /* Read callback */
} Port;

#include <dos.h>
extern void (far *ReplyHook)(char);  /* Shared by ReadReply and SetReplyHook */
extern unsigned ReadReplyValue;  /* Referenced by ReadReply */
extern int (far *IdleHook)(), (far *CancelHook)();  /* Idle hook shared across routines */
extern long far Millis();

/* Read a modem response until carriage return or timeout. Uses Millis and IdleHook. */
long far ReadReply(Port far *port, long timeout, char far *reply, int size)
{
    int result;  /* Result from CancelHook */
    int used, ch;  /* Used, Passed to ReplyHook */
    long limit = Millis() + timeout;  /* Result from Millis */
    long left;  /* Value returned to the caller */

    used = 0;
    size--;
    if (size <= 0)
        return -7L;
    for (;;) {
        result = CancelHook(port);
        if (result < 0)
            break;
        ch = port->read(port);
        if (ch >= 0) {
            if (MK_FP(ReadReplyValue, (unsigned)ReplyHook))
                ReplyHook(ch);
            if (ch == 13)
                break;
            if (ch == 10)
                continue;
            reply[used] = ch;
            used++;
            size--;
            if (size <= 0)
                break;
        } else if (ch == -8) {
            result = IdleHook(port);
            if (result < 0)
                break;
            if (Millis() >= limit)
                break;
        } else {
            result = ch;
            break;
        }
    }
    reply[used] = 0;
    if (result < 0)
        return result;
    left = limit - Millis();
    if (left < 0)
        left = 0;
    return left;
}
