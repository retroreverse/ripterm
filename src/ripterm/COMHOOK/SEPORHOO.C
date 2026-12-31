/* Set port hook. */

extern long PortHook;

void far SetPortHook(long handler)
{
    PortHook = handler;
}
