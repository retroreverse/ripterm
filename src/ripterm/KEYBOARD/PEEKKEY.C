/* Peek key. */

extern int KeysReady;
extern char KeyFlagsFn;
extern int far int86();

int far InitKeys() { }

int far PeekKey(void)
{
    char regs[16];

    if (!KeysReady) {
        InitKeys();
    }
    (*(char *)(regs + 1)) = KeyFlagsFn;
    int86(22, regs, regs);
    return (*(int *)regs);
}
