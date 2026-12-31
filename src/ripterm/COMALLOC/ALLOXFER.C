/* Alloc transfer. */

extern int far calloc();

void far AllocXfer(int size)
{
    calloc(1, size);
}
