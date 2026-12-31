/* Image allocator. */

extern long AllocHook;  /* Allocate hook shared across routines */

/* Set allocate hook to handler. */
void far ImageAllocator(long handler)
{
    AllocHook = handler;
}
