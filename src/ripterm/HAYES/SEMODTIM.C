/* Set modem time. */

extern long ReplyTime;  /* Shared by SetModemTime and SetReplyTime */

/* Set reply time to timeout. */
void far SetModemTime(long timeout)
{
    ReplyTime = timeout;
}
