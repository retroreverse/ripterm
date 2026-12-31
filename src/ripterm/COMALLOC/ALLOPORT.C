/* Alloc port. */

extern int far calloc();

void far AllocPort(int size)
{
    calloc(1, size);
}
