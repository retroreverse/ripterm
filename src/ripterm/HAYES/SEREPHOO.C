/* Set reply hook. */

extern long ReplyHook;

void far SetReplyHook(long handler)
{
    ReplyHook = handler;
}
