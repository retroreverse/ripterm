/* Allocate a block for the graphics driver. */

extern int far GetMemory();

void far _graphgetmem(int size)
{
    GetMemory(size);
}
