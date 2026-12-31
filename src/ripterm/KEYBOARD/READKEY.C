/* Read a key through the selected BIOS service. */

extern int KeysReady;
extern char ReadKeyFn;
extern int far int86();

int far InitKeys() { }
int far CheckBreak() { }

int far ReadKey(void)
{
    char regs[16];

    if (!KeysReady) {
        InitKeys();
    }
    (*(char *)(regs + 1)) = ReadKeyFn;
    int86(22, regs, regs);
    if (!(*(int *)regs)) {
        return 0;
    }
    if ((*(unsigned char *)regs) == 224) {
        (*(char *)regs) = 0;
    }
    if ((*(char *)regs) != 0) {
        (*(char *)(regs + 1)) = 0;
    }
    CheckBreak();
    return (*(int *)regs);
}
