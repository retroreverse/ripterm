/* Set cancel hook. */

extern long CancelHook;

void far SetCancelHook(long handler)
{
    CancelHook = handler;
}
