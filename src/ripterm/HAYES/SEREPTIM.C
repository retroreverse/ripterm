/* Set reply time. */

extern long ReplyTime;
extern long ReplyLimit;

void far SetReplyTime(long timeout, long limit)
{
    if (limit) {
        ReplyLimit = limit;
    }
    ReplyTime = (-timeout);
}
