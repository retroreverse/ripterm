/* Set modem time. */

extern long ReplyTime;

void far SetModemTime(long timeout)
{
    ReplyTime = timeout;
}
