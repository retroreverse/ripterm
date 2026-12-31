/* Alloc transfer. */

extern int far calloc();

/* Allocate transfer. Calls calloc. */
void far AllocXfer(int size)
{
    calloc(1, size);
}
