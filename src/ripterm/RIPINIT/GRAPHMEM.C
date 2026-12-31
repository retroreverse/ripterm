/* Allocate a block for the graphics driver. */

extern int far GetMemory();

/* Allocate a block for the graphics driver. Calls GetMemory. */
void far _graphgetmem(int size)
{
    GetMemory(size);
}
