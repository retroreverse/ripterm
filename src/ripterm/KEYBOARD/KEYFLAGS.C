/* Key flags. */

extern int KeysReady;
extern char ReadKeyFn;
extern int far int86();

int far InitKeys() { }
int far CheckBreak() { }

int far KeyFlags(void)
{
    char regs[16];

    if (!KeysReady) {
        InitKeys();
    }
    (*(char *)(regs + 1)) = ReadKeyFn;
    int86(22, regs, regs);
    CheckBreak();
    return (*(int *)regs);
}
