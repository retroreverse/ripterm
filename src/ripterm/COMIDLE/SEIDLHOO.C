/* Set idle hook. */

extern long IdleHook;  /* Idle hook shared across routines */

/* Set idle hook to handler. */
void far SetIdleHook(long handler)
{
    IdleHook = handler;
}
