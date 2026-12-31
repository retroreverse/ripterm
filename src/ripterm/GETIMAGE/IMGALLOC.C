/* Image allocator. */

extern long AllocHook;

void far ImageAllocator(long handler)
{
    AllocHook = handler;
}
