/* Set idle hook. */

extern long IdleHook;

void far SetIdleHook(long handler)
{
    IdleHook = handler;
}
