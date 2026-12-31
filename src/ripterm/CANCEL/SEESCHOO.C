/* Set cancel hook. */

extern long CancelHook;  /* Shared by SetCancelHook and ReadReply */

/* Set cancel hook to handler. */
void far SetCancelHook(long handler)
{
    CancelHook = handler;
}
