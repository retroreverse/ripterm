/* Clear alloc. */

extern long far malloc();
extern int far setmem(char far *, int, char);

long far ClearAlloc(int size)
{
    long block;

    if ((block = malloc(size))) {
        setmem((*(char far * *)&block), size, (char)0);
    }
    return block;
}
