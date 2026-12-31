/* Set port hook. */

extern long PortHook;  /* Shared by CallPortHook and SetPortHook */

/* Set port hook to handler. */
void far SetPortHook(long handler)
{
    PortHook = handler;
}
