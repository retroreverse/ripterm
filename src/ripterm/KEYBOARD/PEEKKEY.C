/* Peek key. */

extern int KeysReady;  /* Keys ready shared across routines */
extern char KeyFlagsFn;  /* Shared by InitKeys and PeekKey */
extern int far int86();

/* Local call target for BCC. The object joiner resolves InitKeys in its own module. */
int far InitKeys() { }

/* Peek key. Calls InitKeys. */
int far PeekKey(void)
{
    char regs[16];  /* Regs */

    if (!KeysReady) {
        InitKeys();
    }
    (*(char *)(regs + 1)) = KeyFlagsFn;
    int86(22, regs, regs);
    return (*(int *)regs);
}
