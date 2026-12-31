/* Set reply time. */

extern long ReplyTime;  /* Shared by SetModemTime and SetReplyTime */
extern long ReplyLimit;  /* Shared by AtCommand and SetReplyTime */

/* Set reply time. Called by HangUp. */
void far SetReplyTime(long timeout, long limit)
{
    if (limit) {
        ReplyLimit = limit;
    }
    ReplyTime = (-timeout);
}
