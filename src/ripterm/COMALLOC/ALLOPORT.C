/* Alloc port. */

extern int far calloc();

/* Allocate port. Calls calloc. */
void far AllocPort(int size)
{
    calloc(1, size);
}
