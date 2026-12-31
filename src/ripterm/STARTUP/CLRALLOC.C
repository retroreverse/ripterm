/* Clear alloc. */

extern long far malloc();
extern int far setmem(char far *, int, char);

/* Clear allocate. Calls malloc and setmem. */
long far ClearAlloc(int size)
{
    long block;  /* Result from malloc */

    if ((block = malloc(size))) {
        setmem((*(char far * *)&block), size, (char)0);
    }
    return block;
}
