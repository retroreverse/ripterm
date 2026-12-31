/* Packed DOS date. */

extern int far intdos();

/* Read the current date from DOS. */
int far Today(void)
{
    char regs[16];  /* Passed to intdos */

    (*(char *)(regs + 1)) = 42;
    intdos(regs, regs);
    return (((*(unsigned char *)(regs + 7)) << 5) + (*(unsigned char *)(regs
        + 6))) + (((*(unsigned int *)(regs + 4)) - 1980u) << 9);
}
