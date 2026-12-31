/* Set reply hook. */

extern long ReplyHook;  /* Shared by ReadReply and SetReplyHook */

/* Set reply hook to handler. */
void far SetReplyHook(long handler)
{
    ReplyHook = handler;
}
